import os
import hashlib
from Crypto.Cipher import AES
from Crypto.PublicKey import RSA
from Crypto.Cipher import PKCS1_OAEP
from Crypto.Signature import pkcs1_15
from Crypto.Hash import SHA256
from secretsharing import PlaintextToHexSecretSharer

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
        print("Incorrect decryption or tampered file!")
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

# Generate a digital signature
def generate_signature(data, rsa_private_key):
    hash_obj = SHA256.new(data)
    signer = pkcs1_15.new(rsa_private_key)
    signature = signer.sign(hash_obj)
    return signature

# Verify the digital signature
def verify_signature(data, signature, rsa_public_key):
    hash_obj = SHA256.new(data)
    verifier = pkcs1_15.new(rsa_public_key)
    try:
        verifier.verify(hash_obj, signature)
        print("The signature is valid.")
    except (ValueError, TypeError):
        print("The signature is invalid.")

# Shamir's Secret Sharing - Split the AES key into parts
def split_aes_key(aes_key, num_parts=3, threshold=2):
    aes_key_hex = aes_key.hex()
    shares = PlaintextToHexSecretSharer.split_secret(aes_key_hex, threshold, num_parts)
    return shares

# Shamir's Secret Sharing - Reconstruct the AES key from parts
def reconstruct_aes_key(shares):
    reconstructed_hex = PlaintextToHexSecretSharer.recover_secret(shares)
    return bytes.fromhex(reconstructed_hex)

# Example usage
if __name__ == "__main__":
    # 1. Generate AES key
    aes_key = generate_aes_key()
    print(f"AES Key: {aes_key.hex()}")

    # 2. Encrypt the file with AES
    file_path = "example.txt"  # Ensure you have this file
    encrypted_data, tag, nonce = encrypt_file(file_path, aes_key)
    print("File encrypted with AES.")

    # 3. Split the AES key into 3 parts using Shamir's Secret Sharing
    shares = split_aes_key(aes_key)
    print("Shamir's Secret Sharing - Key parts generated.")

    # 4. Reconstruct the AES key from parts (in real use, this would be done by another user)
    reconstructed_aes_key = reconstruct_aes_key(shares[:2])  # Using threshold=2, so 2 parts needed
    print(f"Reconstructed AES Key: {reconstructed_aes_key.hex()}")

    # 5. Decrypt the file with AES (after reconstructing the key)
    decrypted_data = decrypt_file(file_path, reconstructed_aes_key, tag, nonce)
    if decrypted_data:
        print("File decrypted successfully.")
        with open("decrypted_example.txt", "wb") as f:
            f.write(decrypted_data)

    # 6. Generate RSA keys and encrypt the AES key
    rsa_private_key, rsa_public_key = generate_rsa_keys()
    encrypted_aes_key = encrypt_aes_key_with_rsa(aes_key, rsa_public_key)
    print("AES key encrypted with RSA public key.")

    # 7. Decrypt the AES key using RSA private key
    decrypted_aes_key = decrypt_aes_key_with_rsa(encrypted_aes_key, rsa_private_key)
    print(f"Decrypted AES key using RSA: {decrypted_aes_key.hex()}")

    # 8. Generate and verify a digital signature
    signature = generate_signature(encrypted_data, rsa_private_key)
    verify_signature(encrypted_data, signature, rsa_public_key)
