from flask import Flask, request, jsonify
import arelle
from arelle import Cntlr
import os

# Initialize Flask app
app = Flask(__name__)

# Define a function to validate the XBRL file using Arelle
def validate_xbrl(file_path):
    # Create a controller instance for Arelle
    controller = Cntlr.Cntlr()
    
    # Load the XBRL file into Arelle
    model_xbrl = controller.modelManager.load(file_path)
    
    # Perform validation
    results = model_xbrl.modelDocument.validate()
    
    # Return validation results (a list of errors/warnings)
    return results

@app.route('/validate', methods=['POST'])
def validate_file():
    # Check if a file is part of the request
    if 'file' not in request.files:
        return jsonify({"error": "No file part"}), 400
    
    file = request.files['file']
    
    # If no file is selected
    if file.filename == '':
        return jsonify({"error": "No selected file"}), 400
    
    # Save the file to a temporary location
    file_path = os.path.join('uploads', file.filename)
    file.save(file_path)
    
    # Validate the XBRL file using Arelle
    try:
        validation_results = validate_xbrl(file_path)
        # Format results (you may need to adjust this based on Arelle's output)
        return jsonify({"validation_results": validation_results}), 200
    except Exception as e:
        return jsonify({"error": f"Error during validation: {str(e)}"}), 500
    finally:
        # Optionally, remove the uploaded file after validation
        if os.path.exists(file_path):
            os.remove(file_path)

# Define main entry point
if __name__ == '__main__':
    # Make sure uploads directory exists
    if not os.path.exists('uploads'):
        os.makedirs('uploads')
    
    # Run the Flask app
    app.run(debug=True)
