#include <gst/gst.h>
#include <gst/rtsp-server/rtsp-server.h>
#include <glib.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include "ipdevice.h"
#define RTSP_PORT 8554
#define BUF_SIZEn 128
typedef struct {
    gchar *video1;
    gchar *video2;
    GMutex lock;
    GstElement *selector;
    gboolean current_video; // FALSE = video1, TRUE = video2
    GMainLoop *loop;
    GstRTSPServer *server;
} AppState;
static AppState app_state = {0};
static void handle_signal(int sig) {
    g_print("\nShutting down server...\n");
    g_main_loop_quit(app_state.loop);
}
static gboolean switch_video(gpointer data) {
    g_mutex_lock(&app_state.lock);
    if (app_state.selector) {
        const gchar *pad_name = app_state.current_video ? "sink_1" :
"sink_0";
        GstPad *pad = gst_element_get_static_pad(app_state.selector,
pad_name);
        if (pad) {
            g_object_set(app_state.selector, "active-pad", pad, NULL);
            g_print("Switched to %s\n", app_state.current_video ? "Video2" : "Video1");
            app_state.current_video = !app_state.current_video;
            gst_object_unref(pad);
        }
    }
    g_mutex_unlock(&app_state.lock);
    return G_SOURCE_CONTINUE;
}
static void on_pad_added(GstElement *src, GstPad *new_pad, gpointer data) {
    GstElement *queue = GST_ELEMENT(data);
    GstPad *sink_pad = gst_element_get_static_pad(queue, "sink");
    if (gst_pad_link(new_pad, sink_pad) != GST_PAD_LINK_OK) {
        g_printerr("Failed to link pads\n");
    }
    gst_object_unref(sink_pad);
}
static void media_configure(GstRTSPMediaFactory *factory, GstRTSPMedia *media, gpointer data) {
    GstElement *pipeline = gst_rtsp_media_get_element(media);
    g_mutex_lock(&app_state.lock);
    GstElement *selector = gst_bin_get_by_name(GST_BIN(pipeline), "main_selector");
    if (!selector) {
        g_printerr("Failed to get selector from pipeline\n");
        g_mutex_unlock(&app_state.lock);
        gst_object_unref(pipeline);
        return;
    }
    if (app_state.selector) gst_object_unref(app_state.selector);
    app_state.selector = selector;
    gst_object_ref(selector);
    // Create and configure video sources
    GstElement *video1 = gst_element_factory_make("uridecodebin", "src1");
    GstElement *video2 = gst_element_factory_make("uridecodebin", "src2");
    GstElement *queue1 = gst_element_factory_make("queue", "queue1");    GstElement *convert1 = gst_element_factory_make("videoconvert", "convert1");
    GstElement *queue2 = gst_element_factory_make("queue", "queue2");    GstElement *convert2 = gst_element_factory_make("videoconvert", "convert2");
    if (!video1 || !video2 || !queue1 || !convert1 || !queue2 || !convert2) {
        g_printerr("Failed to create elements\n");
        g_mutex_unlock(&app_state.lock);
        gst_object_unref(pipeline);
        return;
    }
    // Set video URIs with file:// prefix
    gchar *uri1 = g_strdup_printf("file://%s", app_state.video1);
    gchar *uri2 = g_strdup_printf("file://%s", app_state.video2);
    g_object_set(video1, "uri", uri1, NULL);
    g_object_set(video2, "uri", uri2, NULL);
    g_free(uri1);
    g_free(uri2);
    // Add elements to pipeline
    gst_bin_add_many(GST_BIN(pipeline),
        video1, queue1, convert1,
        video2, queue2, convert2,
        NULL);
    // Link video branches
    if (!gst_element_link_many(queue1, convert1, NULL)) {
        g_printerr("Failed to link video1 elements\n");
    }
    g_signal_connect(video1, "pad-added", G_CALLBACK(on_pad_added), queue1);
    if (!gst_element_link_many(queue2, convert2, NULL)) {
        g_printerr("Failed to link video2 elements\n");
    }
    g_signal_connect(video2, "pad-added", G_CALLBACK(on_pad_added), queue2);
    // Connect to selector
    GstPad *conv1_src = gst_element_get_static_pad(convert1, "src");
    GstPad *sink0 = gst_element_request_pad_simple(selector, "sink_%u");
    if (gst_pad_link(conv1_src, sink0) != GST_PAD_LINK_OK) {
        g_printerr("Failed to link video1 to selector\n");
    }
    gst_object_unref(conv1_src);
    gst_object_unref(sink0);
    GstPad *conv2_src = gst_element_get_static_pad(convert2, "src");
    GstPad *sink1 = gst_element_request_pad_simple(selector, "sink_%u");
    if (gst_pad_link(conv2_src, sink1) != GST_PAD_LINK_OK) {
        g_printerr("Failed to link video2 to selector\n");
    }
    gst_object_unref(conv2_src);
    gst_object_unref(sink1);
    // Set initial active pad
    GstPad *active_pad = gst_element_get_static_pad(selector, "sink_0");
    if (active_pad) {
        g_object_set(selector, "active-pad", active_pad, NULL);
        gst_object_unref(active_pad);
    }
    g_mutex_unlock(&app_state.lock);
    gst_object_unref(pipeline);
}
int main(int argc, char *argv[]) {
    if (argc != 3) {
        g_printerr("Usage: %s <video1> <video2>\n", argv[0]);
        return EXIT_FAILURE;
    }
    // Initialize app state
    g_mutex_init(&app_state.lock);
    app_state.video1 = g_strdup(argv[1]);
    app_state.video2 = g_strdup(argv[2]);
    app_state.current_video = FALSE;
    gst_init(&argc, &argv);
    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);
    // Create main loop and RTSP server
    app_state.loop = g_main_loop_new(NULL, FALSE);
    app_state.server = gst_rtsp_server_new();
    // Configure server
    gst_rtsp_server_set_service(app_state.server, g_strdup_printf("%d", RTSP_PORT));
    GstRTSPMountPoints *mounts = gst_rtsp_server_get_mount_points(app_state.server);
    GstRTSPMediaFactory *factory = gst_rtsp_media_factory_new();
    // Pipeline configuration
    gst_rtsp_media_factory_set_launch(factory,
        "( input-selector name=main_selector ! "
        "videoconvert ! videoscale ! video/x-raw,width=1280,height=720 ! "
        "x264enc tune=zerolatency speed-preset=ultrafast bitrate=2000 ! "
        "video/x-h264,profile=baseline ! "
        "rtph264pay name=pay0 pt=96 config-interval=1 )");
    gst_rtsp_media_factory_set_shared(factory, TRUE);
    g_object_set(factory, "enable-rtsp", TRUE, NULL);
    g_signal_connect(factory, "media-configure", G_CALLBACK(media_configure), NULL);
    gst_rtsp_mount_points_add_factory(mounts, "/stream", factory);
    g_object_unref(mounts);
    // Start server
    if (gst_rtsp_server_attach(app_state.server, NULL) == 0) {
        g_printerr("Failed to start server\n");
        return EXIT_FAILURE;
    }
    // Add periodic video switching (every 10 seconds)
    g_timeout_add_seconds(10, switch_video, NULL);
    // Display server info
    char ip_address[BUF_SIZE];
    get_ip_address(ip_address);
    g_print("RTSP server ready at rtsp://%s:%d/stream\n", ip_address, RTSP_PORT);
    g_print("Stream will automatically switch between videos every 10 seconds\n");
    g_main_loop_run(app_state.loop);
    // Cleanup
    gst_object_unref(app_state.server);
    g_main_loop_unref(app_state.loop);
    if (app_state.selector) gst_object_unref(app_state.selector);
    g_free(app_state.video1);
    g_free(app_state.video2);
    g_mutex_clear(&app_state.lock);
    return EXIT_SUCCESS;

}