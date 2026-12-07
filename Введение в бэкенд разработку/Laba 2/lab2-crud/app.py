from flask import Flask, jsonify, request

app = Flask(__name__)

students = [
    {"id": 1, "name": "Иванов Иван", "group": "ПИЖ-1", "course": 1, "avg_grade": 4.3},
    {"id": 2, "name": "Петров Пётр", "group": "ПИЖ-2", "course": 2, "avg_grade": 3.8},
    {"id": 3, "name": "Сидоров Алексей", "group": "ПИЖ-1", "course": 1, "avg_grade": 4.9},
    {"id": 4, "name": "Смирнов Дмитрий", "group": "ПИЖ-3", "course": 3, "avg_grade": 4.1},
    {"id": 5, "name": "Кузнецов Максим", "group": "ПИЖ-2", "course": 2, "avg_grade": 3.5}
]

next_id = 6


@app.route("/students", methods=["GET"])
def get_students():
    result = students.copy()

    search = request.args.get("search")

    if search:
        result = [
            student for student in result
            if search.lower() in student["name"].lower()
        ]

    sort = request.args.get("sort")
    order = request.args.get("order", "asc")

    if order not in ["asc", "desc"]:
        return jsonify({"error": "Некорректный порядок сортировки"}), 400

    if sort:
        if sort not in ["id", "name", "group", "course", "avg_grade"]:
            return jsonify({"error": "Некорректное поле сортировки"}), 400

        result.sort(
            key=lambda student: student[sort],
            reverse=(order == "desc")
        )

    try:
        page = int(request.args.get("page", 1))
        limit = int(request.args.get("limit", 10))
    except ValueError:
        return jsonify({"error": "Некорректные параметры пагинации"}), 400

    if page < 1 or limit < 1:
        return jsonify({"error": "Page и limit должны быть больше нуля"}), 400

    total = len(result)
    start = (page - 1) * limit
    end = start + limit

    return jsonify({
        "count": total,
        "page": page,
        "limit": limit,
        "items": result[start:end]
    }), 200


@app.route("/students/<int:id>", methods=["GET"])
def get_student(id):
    for student in students:
        if student["id"] == id:
            return jsonify(student), 200

    return jsonify({"error": "Студент не найден"}), 404


def validate_student(data):
    if not isinstance(data, dict):
        return "Необходимо передать JSON-объект"

    for field in ["name", "group", "course", "avg_grade"]:
        if field not in data:
            return f"Поле {field} обязательно"

    if not isinstance(data["name"], str) or not data["name"].strip():
        return "Некорректное имя"

    if not isinstance(data["group"], str) or not data["group"].strip():
        return "Некорректная группа"

    if type(data["course"]) is not int or not 1 <= data["course"] <= 6:
        return "Курс должен быть целым числом от 1 до 6"

    if type(data["avg_grade"]) not in (int, float) or not 2 <= data["avg_grade"] <= 5:
        return "Средний балл должен быть числом от 2 до 5"

    return None


@app.route("/students", methods=["POST"])
def create_student():
    global next_id

    data = request.get_json(silent=True)
    error = validate_student(data)

    if error:
        return jsonify({"error": error}), 400

    new_student = {
        "id": next_id,
        "name": data["name"],
        "group": data["group"],
        "course": data["course"],
        "avg_grade": data["avg_grade"]
    }

    students.append(new_student)
    next_id += 1

    return jsonify(new_student), 201


@app.route("/students/<int:id>", methods=["PUT"])
def update_student(id):
    for student in students:
        if student["id"] == id:
            data = request.get_json(silent=True)
            error = validate_student(data)

            if error:
                return jsonify({"error": error}), 400

            student["name"] = data["name"]
            student["group"] = data["group"]
            student["course"] = data["course"]
            student["avg_grade"] = data["avg_grade"]

            return jsonify(student), 200

    return jsonify({"error": "Студент не найден"}), 404


@app.route("/students/<int:id>", methods=["DELETE"])
def delete_student(id):
    for student in students:
        if student["id"] == id:
            students.remove(student)
            return "", 204

    return jsonify({"error": "Студент не найден"}), 404


if __name__ == "__main__":
    app.run(port=5000, debug=True)