from flask import Flask, jsonify, request

app = Flask(__name__)

items = [
    {"id": 1, "name": "Товар 1", "price": 100, "quantity": 5},
    {"id": 2, "name": "Товар 2", "price": 200, "quantity": 3},
    {"id": 3, "name": "Товар 3", "price": 300, "quantity": 10}
]

next_id = 4

@app.route("/items", methods=["GET"])
def get_items():
    return jsonify({
        "count": len(items),
        "items": items
    })


@app.route("/items/<int:id>", methods=["GET"])
def get_item(id):
    for item in items:
        if item["id"] == id:
            return jsonify(item)

    return jsonify({"error": "Элемент не найден"}), 404


@app.route("/items", methods=["POST"])
def create_item():
    global next_id


    data = request.get_json(silent=True)


    if not isinstance(data, dict) or not data.get("name") or "price" not in data:
        return jsonify({"error": "Поля name и price обязательны"}), 400


    new_item = {
        "id": next_id,
        "name": data["name"],
        "price": data["price"],
        "quantity": data.get("quantity", 0)
    }


    items.append(new_item)
    next_id += 1


    return jsonify(new_item), 201


@app.route("/items/<int:id>", methods=["PUT"])
def update_item(id):
    for item in items:
        if item["id"] == id:
            data = request.get_json(silent=True)

            if not isinstance(data, dict) or not data.get("name") or "price" not in data:
                return jsonify({"error": "Поля name и price обязательны"}), 400

            item["name"] = data["name"]
            item["price"] = data["price"]
            item["quantity"] = data.get("quantity", 0)

            return jsonify(item), 200

    return jsonify({"error": "Элемент не найден"}), 404


@app.route("/items/<int:id>", methods=["DELETE"])
def delete_item(id):
    for item in items:
        if item["id"] == id:
            items.remove(item)
            return "", 204

    return jsonify({"error": "Элемент не найден"}), 404

if __name__ == "__main__":
    app.run(port=5000, debug=True)
