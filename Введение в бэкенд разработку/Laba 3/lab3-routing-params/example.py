from flask import Flask, jsonify, request
import time

app = Flask(__name__)

cities = [
    {"id": 1, "name": "Москва", "population": 13000000, "country": "Россия", "area": 2561},
    {"id": 2, "name": "Санкт-Петербург", "population": 5600000, "country": "Россия", "area": 1439},
    {"id": 3, "name": "Новосибирск", "population": 1600000, "country": "Россия", "area": 505},
    {"id": 4, "name": "Екатеринбург", "population": 1500000, "country": "Россия", "area": 1112},
    {"id": 5, "name": "Казань", "population": 1250000, "country": "Россия", "area": 425}
]


@app.before_request
def log_request():
    print(f"[{time.strftime('%Y-%m-%d %H:%M:%S')}] {request.method} {request.path}")


def find_city(city_id):
    try:
        city_id = int(city_id)
    except ValueError:
        return None, (jsonify({"error": "ID должен быть целым числом"}), 400)

    for city in cities:
        if city["id"] == city_id:
            return city, None

    return None, (jsonify({"error": "Город не найден"}), 404)


@app.route("/cities")
def get_cities():
    if request.args:
        return search_cities()
    return jsonify({"count": len(cities), "cities": cities})


@app.route("/cities/<city_id>")
def get_city(city_id):
    city, error = find_city(city_id)
    if error is not None:
        return error
    return jsonify(city)


@app.route("/cities/<city_id>/area")
def get_city_area(city_id):
    city, error = find_city(city_id)
    if error is not None:
        return error
    return jsonify({"city": city["name"], "area": city["area"], "unit": "км²"})


@app.route("/countries/<country>/cities")
def get_country_cities(country):
    filtered = [city for city in cities if city["country"].lower() == country.lower()]
    return jsonify({"country": country, "count": len(filtered), "cities": filtered})


@app.route("/cities/search")
def search_cities():
    result = cities.copy()
    search = request.args.get("search")
    country = request.args.get("country")

    if search:
        result = [city for city in result if search.lower() in city["name"].lower()]
    if country:
        result = [city for city in result if city["country"].lower() == country.lower()]

    sort = request.args.get("sort")
    order = request.args.get("order", "asc")
    if order not in ["asc", "desc"]:
        return jsonify({"error": "order должен быть asc или desc"}), 400
    if sort is not None:
        if sort not in ["id", "name", "population", "area"]:
            return jsonify({"error": "Некорректное поле сортировки"}), 400
        result.sort(key=lambda city: city[sort], reverse=(order == "desc"))

    try:
        page = int(request.args.get("page", 1))
        limit = int(request.args.get("limit", 10))
    except ValueError:
        return jsonify({"error": "page и limit должны быть целыми числами"}), 400

    if page < 1:
        return jsonify({"error": "page должен быть >= 1"}), 400
    if not 1 <= limit <= 100:
        return jsonify({"error": "limit должен быть от 1 до 100"}), 400

    start = (page - 1) * limit
    return jsonify({
        "count": len(result),
        "page": page,
        "limit": limit,
        "totalPages": (len(result) + limit - 1) // limit,
        "cities": result[start:start + limit]
    })


@app.route("/cities/<city_id>/details")
def get_city_details(city_id):
    city, error = find_city(city_id)
    if error is not None:
        return error
    districts = [
        {"id": 1, "name": "Центральный", "cityId": city["id"]},
        {"id": 2, "name": "Северный", "cityId": city["id"]}
    ]
    return jsonify({
        "city": city,
        "districts": districts,
        "attractions": ["Кремль", "Парк", "Музей"]
    })


@app.route("/countries/<country>/cities/<city_id>")
def get_country_city(country, city_id):
    city, error = find_city(city_id)
    if error is not None:
        return error
    if city["country"].lower() != country.lower():
        return jsonify({"error": "Город не найден в указанной стране"}), 404
    return jsonify({"country": country, "city": city})


@app.errorhandler(404)
def not_found(error):
    return jsonify({"error": "Маршрут не найден"}), 404


if __name__ == "__main__":
    app.run(port=5000, debug=True)
