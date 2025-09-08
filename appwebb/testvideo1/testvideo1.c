#include <gst/gst.h>
#include <gst/rtsp-server/rtsp-server.h>
#include <glib.h>
#include <signal.h>
#include <stdio.h>

static void handle_signal(int sig);
static gboolean switch_video(gpointer data);
static void on_pad_added(GstElement *src, GstPad *new_pad, gpointer data);
static void media_configure(GstRTSPMediaFactory *factory, GstRTSPMedia *media, gpointer data);

typedef struct {
    gchar *video1;
    gchar *video2;
    guint client_count;
} AppState;

AppState app_state = {0};
GMutex state_mutex;
GMainLoop *loop = NULL;
GstRTSPServer *server = NULL;

// Handle SIGINT/SIGTERM to quit loop
static void handle_signal(int sig) {
    g_print("\n?? Stopping RTSP server...\n");
    g_main_loop_quit(loop);
}

// Generate unique names for internal GStreamer elements
static gchar* generate_unique_name(const gchar *base, gpointer ptr) {
    return g_strdup_printf("%s_%p", base, ptr);
}

// Handle when a new pad is added to decodebin
static void on_pad_added(GstElement *src, GstPad *new_pad, gpointer data) {
    GstElement *selector = GST_ELEMENT(data);
    GstPad *sinkpad = gst_element_request_pad_simple(selector, "sink_%u");

    if (sinkpad && GST_IS_PAD(sinkpad)) {
        if (gst_pad_link(new_pad, sinkpad) != GST_PAD_LINK_OK) {
            g_printerr("Failed to link pads\n");
        } else {
            g_print("Linked pad successfully\n");
        }
        gst_object_unref(sinkpad);
    }
}

// Configure the RTSP media pipeline
static void media_configure(GstRTSPMediaFactory *factory, GstRTSPMedia *media, gpointer data) {
    GstElement *pipeline = gst_rtsp_media_get_element(media);
    g_mutex_lock(&state_mutex);

    gchar *selector_name = generate_unique_name("selector", pipeline);
    gchar *encoder_name = generate_unique_name("encoder", pipeline);

    GstElement *selector = gst_element_factory_make("input-selector", selector_name);
    GstElement *encoder = gst_element_factory_make("x264enc", encoder_name);
    GstElement *payloader = gst_element_factory_make("rtph264pay", NULL);
    GstElement *video1 = gst_element_factory_make("uridecodebin", NULL);
    GstElement *video2 = gst_element_factory_make("uridecodebin", NULL);

    if (!selector || !encoder || !payloader || !video1 || !video2) {
        g_printerr("Failed to create GStreamer elements\n");
        g_mutex_unlock(&state_mutex);
        return;
    }

    g_object_set(encoder,
        "tune", 0x4,          // zerolatency
        "speed-preset", 1,    // ultrafast
        NULL);

    g_object_set(video1, "uri", app_state.video1, NULL);
    g_object_set(video2, "uri", app_state.video2, NULL);

    gst_bin_add_many(GST_BIN(pipeline), video1, video2, selector, encoder, payloader, NULL);

    g_signal_connect(video1, "pad-added", G_CALLBACK(on_pad_added), selector);
    g_signal_connect(video2, "pad-added", G_CALLBACK(on_pad_added), selector);

    if (!gst_element_link_many(selector, encoder, payloader, NULL)) {
        g_printerr("Failed to link selector -> encoder -> payloader\n");
    } else {
        app_state.client_count++;
        g_print("?? Clients connected: %d\n", app_state.client_count);
    }

    g_free(selector_name);
    g_free(encoder_name);
    g_mutex_unlock(&state_mutex);
}

// Dummy function for video switching (extend as needed)
static gboolean switch_video(gpointer data) {
    g_mutex_lock(&state_mutex);
    if (app_state.client_count > 0) {
        g_print("?? Switching video for %d clients...\n", app_state.client_count);
    }
    g_mutex_unlock(&state_mutex);
    return TRUE; // Repeat periodically
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        g_printerr("Usage: %s <video1> <video2>\n", argv[0]);
        return -1;
    }

    gst_init(&argc, &argv);
    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);

    app_state.video1 = g_strdup(argv[1]);
    app_state.video2 = g_strdup(argv[2]);

    loop = g_main_loop_new(NULL, FALSE);
    server = gst_rtsp_server_new();

    g_object_set(server,
        "service", "8554",
        "address", "0.0.0.0",
        NULL);

    GstRTSPMountPoints *mounts = gst_rtsp_server_get_mount_points(server);
    GstRTSPMediaFactory *factory = gst_rtsp_media_factory_new();

    gst_rtsp_media_factory_set_launch(factory,
        "( input-selector name=selector ! x264enc name=encoder tune=zerolatency speed-preset=ultrafast ! rtph264pay pt=96 )");

    gst_rtsp_media_factory_set_shared(factory, TRUE);
    g_signal_connect(factory, "media-configure", G_CALLBACK(media_configure), NULL);
    gst_rtsp_mount_points_add_factory(mounts, "/stream", factory);
    g_object_unref(mounts);

    if (gst_rtsp_server_attach(server, NULL) == 0) {
        g_printerr("❌ Failed to start RTSP server\n");
        return -1;
    }

    g_timeout_add_seconds(10, switch_video, NULL);
    g_print("?? RTSP Server is live at: rtsp://localhost:8554/stream\n");
    g_main_loop_run(loop);

    // Cleanup
    gst_object_unref(server);
    g_main_loop_unref(loop);
    g_free(app_state.video1);
    g_free(app_state.video2);
    return 0;
}

