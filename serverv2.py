import os
from flask import Flask, request, send_from_directory, render_template, jsonify
from Crypto.Cipher import AES
from Crypto.PublicKey import RSA
from Crypto.Cipher import PKCS1_OAEP

app = Flask(__name__)

UPLOAD_FOLDER = 'static/uploads'
if not os.path.exists(UPLOAD_FOLDER):
    os.makedirs(UPLOAD_FOLDER)
app.config['UPLOAD_FOLDER'] = UPLOAD_FOLDER

# AES key generation (256 bits)
def generate_aes_key():
    return os.urandom(32)  # AES-256

# Encrypt a file with AES
def encrypt_file(file_path, aes_key):
    cipher = AES.new(aes_key, AES.MODE_GCM)
    with open(file_path, 'rb') as f:
        plaintext = f.read()
    ciphertext, tag = cipher.encrypt_and_digest(plaintext)
    nonce = cipher.nonce
    return ciphertext, tag, nonce

# Decrypt a file with AES
def decrypt_file(file_path, aes_key, tag, nonce):
    cipher = AES.new(aes_key, AES.MODE_GCM, nonce=nonce)
    with open(file_path, 'rb') as f:
        ciphertext = f.read()
    try:
        decrypted_data = cipher.decrypt_and_verify(ciphertext, tag)
    except ValueError:
        return None
    return decrypted_data

# RSA key pair generation
def generate_rsa_keys():
    private_key = RSA.generate(2048)
    public_key = private_key.publickey()
    return private_key, public_key

# Encrypt the AES key with RSA public key
def encrypt_aes_key_with_rsa(aes_key, rsa_public_key):
    cipher_rsa = PKCS1_OAEP.new(rsa_public_key)
    encrypted_aes_key = cipher_rsa.encrypt(aes_key)
    return encrypted_aes_key

# Decrypt the AES key with RSA private key
def decrypt_aes_key_with_rsa(encrypted_aes_key, rsa_private_key):
    cipher_rsa = PKCS1_OAEP.new(rsa_private_key)
    aes_key = cipher_rsa.decrypt(encrypted_aes_key)
    return aes_key

# Routes for handling web requests
@app.route('/')
def index():
    return render_template('index.html')

@app.route('/upload', methods=['POST'])
def upload_file():
    # Get the file from the form
    file = request.files['file']
    if file:
        file_path = os.path.join(app.config['UPLOAD_FOLDER'], file.filename)
        file.save(file_path)
        
        # Generate AES key
        aes_key = generate_aes_key()
        
        # Encrypt the file with AES
        encrypted_data, tag, nonce = encrypt_file(file_path, aes_key)
        
        # Encrypt the AES key with RSA public key
        rsa_private_key, rsa_public_key = generate_rsa_keys()
        encrypted_aes_key = encrypt_aes_key_with_rsa(aes_key, rsa_public_key)
        
        # Provide results to the user
        return render_template('index.html', 
                               message="File uploaded and encrypted.",
                               encrypted_aes_key=encrypted_aes_key.hex(),
                               file_path=file_path)
    
    return 'No file uploaded!', 400

@app.route('/download/<filename>', methods=['GET'])
def download_file(filename):
    return send_from_directory(app.config['UPLOAD_FOLDER'], filename)

@app.route('/decrypt', methods=['POST'])
def decrypt_file_route():
    # Ensure 'encrypted_aes_key' and 'file_path' are in the form
    if 'encrypted_aes_key' not in request.form or 'file_path' not in request.form:
        return jsonify({'error': 'Missing required data: encrypted_aes_key or file_path'}), 400
    
    file_path = request.form['file_path']
    encrypted_aes_key_hex = request.form['encrypted_aes_key']
    encrypted_aes_key = bytes.fromhex(encrypted_aes_key_hex)
    
    # Retrieve the RSA private key (for now, generate a new one each time)
    rsa_private_key, rsa_public_key = generate_rsa_keys()
    
    # Decrypt the AES key using RSA private key
    aes_key = decrypt_aes_key_with_rsa(encrypted_aes_key, rsa_private_key)
    
    # Decrypt the file with AES
    # The tag and nonce must be provided for decryption, so we need to fix that.
    try:
        with open(file_path, 'rb') as f:
            encrypted_data, tag, nonce = f.read(), None, None  # The real tag and nonce should come here.
        
        decrypted_data = decrypt_file(file_path, aes_key, tag, nonce)
        
        if decrypted_data:
            decrypted_file_path = os.path.join(app.config['UPLOAD_FOLDER'], 'decrypted_' + os.path.basename(file_path))
            with open(decrypted_file_path, 'wb') as f:
                f.write(decrypted_data)
            
            return render_template('index.html', 
                                   message="File decrypted successfully!",
                                   decrypted_file_path=decrypted_file_path)
        else:
            return jsonify({'error': 'Decryption failed due to incorrect tag or nonce'}), 400

    except Exception as e:
        return jsonify({'error': str(e)}), 500

if __name__ == '__main__':
    app.run(debug=True)
