from flask import Flask, request, jsonify
import numpy as np
import cv2
import tensorflow as tf

app = Flask(__name__)

# ==========================================
# LOAD MODEL
# ==========================================
model = tf.keras.models.load_model(
    "C:/Users/SREENIVASA BHAKTHAN/Downloads/tomato_binary_model_clean.keras"
)

# ==========================================
# 1️⃣ STRONG LEAF DETECTION
# ==========================================
def is_leaf_present(img):

    img = cv2.resize(img, (256, 256))
    hsv = cv2.cvtColor(img, cv2.COLOR_BGR2HSV)

    # Green color range
    lower_green = np.array([25, 40, 40])
    upper_green = np.array([90, 255, 255])

    mask = cv2.inRange(hsv, lower_green, upper_green)

    green_pixels = np.sum(mask > 0)
    total_pixels = 256 * 256

    green_ratio = green_pixels / total_pixels

    print("Green ratio:", green_ratio)

    # Require at least 15% green area
    if green_ratio < 0.15:
        return False

    return True


# ==========================================
# 2️⃣ INFECTION CALCULATION
# ==========================================
def calculate_infection_percentage(img):

    img = cv2.resize(img, (256, 256))
    hsv = cv2.cvtColor(img, cv2.COLOR_BGR2HSV)

    # Leaf mask
    lower_green = np.array([25, 40, 40])
    upper_green = np.array([90, 255, 255])
    leaf_mask = cv2.inRange(hsv, lower_green, upper_green)

    # Yellow mask
    lower_yellow = np.array([15, 40, 40])
    upper_yellow = np.array([40, 255, 255])

    # Brown mask
    lower_brown = np.array([5, 50, 20])
    upper_brown = np.array([20, 255, 200])

    mask_yellow = cv2.inRange(hsv, lower_yellow, upper_yellow)
    mask_brown = cv2.inRange(hsv, lower_brown, upper_brown)

    disease_mask = mask_yellow + mask_brown
    disease_on_leaf = cv2.bitwise_and(disease_mask, disease_mask, mask=leaf_mask)

    infected_pixels = np.sum(disease_on_leaf > 0)
    total_leaf_pixels = np.sum(leaf_mask > 0)

    if total_leaf_pixels == 0:
        return 0

    infection_percentage = (infected_pixels / total_leaf_pixels) * 100
    return infection_percentage


# ==========================================
# 3️⃣ MAIN PREDICT ROUTE
# ==========================================
@app.route('/predict', methods=['POST'])
def predict():

    file_bytes = request.data

    if not file_bytes:
        return "No image received", 400

    npimg = np.frombuffer(file_bytes, np.uint8)
    img = cv2.imdecode(npimg, cv2.IMREAD_COLOR)

    if img is None:
        return "Invalid image format", 400

    print("Image received")

    # STEP 1 → LEAF CHECK
    if not is_leaf_present(img):
        return jsonify({
            "severity_level": -1,
            "status": "No leaf detected",
            "confidence": 0,
            "infection_percentage": 0
        })

    # STEP 2 → MODEL PREDICTION
    img_model = cv2.resize(img, (224, 224))
    img_model = img_model / 255.0
    img_model = np.expand_dims(img_model, axis=0)

    prediction = model.predict(img_model)[0][0]

    print("Model confidence:", prediction)

    # Require strong confidence to classify as diseased
    if prediction < 0.6:
        return jsonify({
            "severity_level": 0,
            "status": "Healthy",
            "confidence": float(prediction),
            "infection_percentage": 0
        })

    # STEP 3 → INFECTION %
    infection_percentage = calculate_infection_percentage(img)

    # If infection very low → treat as healthy
    if infection_percentage < 5:
        return jsonify({
            "severity_level": 0,
            "status": "Healthy",
            "confidence": float(prediction),
            "infection_percentage": float(infection_percentage)
        })

    # STEP 4 → SEVERITY ASSIGNMENT
    if infection_percentage < 15:
        severity = "Mild"
        level = 1
    elif infection_percentage < 35:
        severity = "Moderate"
        level = 2
    else:
        severity = "Severe"
        level = 3

    return jsonify({
        "severity_level": level,
        "status": severity,
        "confidence": float(prediction),
        "infection_percentage": float(infection_percentage)
    })


# ==========================================
# RUN SERVER
# ==========================================
if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000)