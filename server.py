from flask import Flask, request, jsonify
from flask_cors import CORS
import subprocess

app = Flask(__name__)
CORS(app)

@app.route('/analyze', methods=['POST'])
def analyze():

    code = request.json['code']

    with open("../temp/code.cpp", "w") as f:
        f.write(code)

    result = subprocess.run(
        ["analyzer.exe"],
        capture_output=True,
        text=True
    )

    print("STDOUT:", result.stdout)
    print("STDERR:", result.stderr)

    return jsonify({"result": result.stdout})


if __name__ == "__main__":
    app.run(debug=True)