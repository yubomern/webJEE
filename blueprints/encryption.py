from flask import Blueprint, render_template, request, send_from_directory, jsonify
from Crypto.Cipher import AES
from Crypto.PublicKey import RSA
from Crypto.Cipher import PKCS1_OAEP
import os

encryption_bp = Blueprint('encryption', __name__)

# AES encryption/decryption and RSA encryption/decryption functions (same as in the original code)

# Upload and encrypt file
@encryption_bp.route('/upload', methods=['POST'])
def upload_file():
    file = request.files['file']
    if file:
        file_path = os.path.join(app.config['UPLOAD_FOLDER'], file.filename)
        file.save(file_path)
        
        aes_key = generate_aes_key()
        encrypted_data, tag, nonce = encrypt_file(file_path, aes_key)
        
        rsa_private_key, rsa_public_key = generate_rsa_keys()
        encrypted_aes_key = encrypt_aes_key_with_rsa(aes_key, rsa_public_key)
        
        return render_template('index.html', 
                               message="File uploaded and encrypted.",
                               encrypted_aes_key=encrypted_aes_key.hex(),
                               file_path=file_path)
    return 'No file uploaded!', 400

# Decrypt file route
@encryption_bp.route('/decrypt', methods=['POST'])
def decrypt_file_route():
    if 'encrypted_aes_key' not in request.form or 'file_path' not in request.form:
        return jsonify({'error': 'Missing required data: encrypted_aes_key or file_path'}), 400
    
    file_path = request.form['file_path']
    encrypted_aes_key_hex = request.form['encrypted_aes_key']
    encrypted_aes_key = bytes.fromhex(encrypted_aes_key_hex)
    
    rsa_private_key, rsa_public_key = generate_rsa_keys()
    aes_key = decrypt_aes_key_with_rsa(encrypted_aes_key, rsa_private_key)
    
    try:
        with open(file_path, 'rb') as f:
            encrypted_data, tag, nonce = f.read(), None, None
        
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
