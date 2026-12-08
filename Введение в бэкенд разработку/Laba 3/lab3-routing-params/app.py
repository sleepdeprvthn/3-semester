from flask import Flask, jsonify, request

app = Flask(__name__)

students = [
    {"id": 1, "name": "Иванов Иван", "group": "ПИЖ-1", "course": 1, "avg_grade": 4.3},
    {"id": 2, "name": "Петров Пётр", "group": "ПИЖ-2", "course": 2, "avg_grade": 3.8},
    {"id": 3, "name": "Сидоров Алексей", "group": "ПИЖ-1", "course": 1, "avg_grade": 4.9},
    {"id": 4, "name": "Смирнов Дмитрий", "group": "ПИЖ-3", "course": 3, "avg_grade": 4.1},
    {"id": 5, "name": "Кузнецов Максим", "group": "ПИЖ-2", "course": 2, "avg_grade": 3.5}
]

grades = {
    1: [5, 4, 4, 5, 4, 4, 5, 4, 4, 4],
    2: [4, 3, 4, 4, 3, 4, 4, 4, 4, 4],
    3: [5, 5, 5, 5, 4, 5, 5, 5, 5, 5],
    4: [4, 4, 4, 5, 4, 4, 4, 4, 4, 4],
    5: [3, 4, 3, 4, 3, 4, 3, 4, 3, 4]
}


def find_student(student_id):
    try:
        student_id = int(student_id)
    except ValueError:
        return None, (jsonify({"error": "ID должен быть целым числом"}), 400)

    for student in students:
        if student["id"] == student_id:
            return student, None

    return None, (jsonify({"error": "Студент не найден"}), 404)


@app.route("/students", methods=["GET"])
def get_students():
    result = students.copy()
    search = request.args.get("search")
    if search:
        result = [student for student in result if search.lower() in student["name"].lower()]

    filter_param = request.args.get("filter")
    if filter_param is not None:
        if ":" not in filter_param:
            return jsonify({"error": "Формат фильтра: field:value"}), 400
        field, value = filter_param.split(":", 1)
        if field not in ["group", "course"] or not value.strip():
            return jsonify({"error": "Допустимые поля фильтра: group, course"}), 400
        if field == "course":
            try:
                value = int(value)
            except ValueError:
                return jsonify({"error": "Курс должен быть целым числом"}), 400
            if not 1 <= value <= 6:
                return jsonify({"error": "Курс должен быть от 1 до 6"}), 400
            result = [student for student in result if student["course"] == value]
        else:
            result = [student for student in result if student["group"].lower() == value.lower()]

    sort = request.args.get("sort", "id")
    order = request.args.get("order", "asc")
    if sort not in ["id", "name", "avg_grade"]:
        return jsonify({"error": "Допустимые поля сортировки: id, name, avg_grade"}), 400
    if order not in ["asc", "desc"]:
        return jsonify({"error": "order должен быть asc или desc"}), 400
    result.sort(key=lambda student: student[sort], reverse=(order == "desc"))

    try:
        page = int(request.args.get("page", 1))
        limit = int(request.args.get("limit", 10))
    except ValueError:
        return jsonify({"error": "page и limit должны быть целыми числами"}), 400

    if page < 1:
        return jsonify({"error": "page должен быть >= 1"}), 400
    if not 1 <= limit <= 100:
        return jsonify({"error": "limit должен быть от 1 до 100"}), 400

    total = len(result)
    start = (page - 1) * limit
    return jsonify({
        "count": total,
        "page": page,
        "limit": limit,
        "totalPages": (total + limit - 1) // limit,
        "items": result[start:start + limit]
    })


@app.route("/students/<student_id>", methods=["GET"])
def get_student(student_id):
    student, error = find_student(student_id)
    if error is not None:
        return error
    return jsonify(student)


@app.route("/students/<student_id>/grades", methods=["GET"])
def get_student_grades(student_id):
    student, error = find_student(student_id)
    if error is not None:
        return error
    return jsonify({
        "student": student["name"],
        "grades": grades[student["id"]],
        "avg_grade": student["avg_grade"]
    })


@app.route("/groups/<group>/students", methods=["GET"])
def get_group_students(group):
    result = [student for student in students if student["group"].lower() == group.lower()]
    if not result:
        return jsonify({"error": "Группа не найдена"}), 404
    return jsonify({"group": group, "count": len(result), "items": result})


@app.errorhandler(404)
def not_found(error):
    return jsonify({"error": "Маршрут не найден"}), 404


if __name__ == "__main__":
    app.run(port=5000, debug=True)
