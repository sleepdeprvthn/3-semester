<div align="center">

МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ РОССИЙСКОЙ ФЕДЕРАЦИИ

Федеральное государственное автономное образовательное учреждение высшего образования

«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»

Институт перспективной инженерии

Департамент цифровых робототехнических систем и электроники

**ОТЧЁТ ПО ЛАБОРАТОРНОЙ РАБОТЕ № 3**

Тема: Маршрутизация, параметры пути и query-параметры

Дисциплина: Введение в бэкенд-разработку

Вариант № 6, средний уровень (комплект 2)

Технология: Python + Flask

</div>

<br>

<div align="right">

Выполнил:

Бахмадов Джамал Анзорович

2 курс, группа ПИЖ-б-о-25-2

Направление подготовки: 09.03.04 «Программная инженерия»

Проверил:

Заведующая МБК

Новикова Е.Н.

</div>

<br>

<div align="center">Ставрополь 2026</div>


---

# Цель работы

Освоить способы передачи данных через URL, параметры пути и query-параметры во Flask. Реализовать вложенные маршруты, поиск, сортировку, фильтрацию и пагинацию, а также проверку параметров с возвратом корректных кодов HTTP.

# Теоретическое обоснование

Маршрутизация сопоставляет HTTP-метод и путь URL с функцией-обработчиком. Во Flask маршруты объявляются декоратором @app.route(). Параметр пути входит непосредственно в URL (например, /students/1), тогда как query-параметры идут после знака ? и считываются через request.args.get(). Тело запроса передаётся отдельно; в данной работе используются GET-запросы без тела.

Вложенные маршруты отражают связь между ресурсами: /students/1/grades возвращает оценки конкретного студента, а /groups/ПИЖ-1/students возвращает студентов группы. Поиск по подстроке выполняется без учёта регистра. Фильтрация оставляет записи, соответствующие условию, а сортировка определяет порядок их выдачи.

Пагинация выбирает часть списка по page и limit; count показывает общее количество подходящих записей до разбиения на страницы. Для проверки параметров используются преобразование типов, диапазоны и белые списки полей. Код 200 означает успешный запрос, 400 - некорректный параметр, 404 - отсутствующий ресурс или маршрут.

# Подготовка проекта

Создан проект Laba 3 с виртуальным окружением .venv и папкой lab3-routing-params. Flask установлен через pip; подготовлены requirements.txt, два сервера и коллекции запросов Postman. Оба приложения используют порт 5000 и debug=True. Запускать их необходимо по очереди.

```powershell
pip install flask
pip freeze > requirements.txt
```

![Рисунок 1 - Подготовка проекта и установка зависимостей](screenshots/00-setup.png)

*Рисунок 1 - Подготовка проекта и установка зависимостей*

# Выполнение практического примера

Практический пример основан на разделе Python + Flask методички. Данные пяти городов хранятся в списке словарей. Функция find_city преобразует ID в целое число и различает ошибки 400 и 404. Маршрут /cities поддерживает query-параметры, а /cities/search является отдельным маршрутом поиска. Это согласует адреса из таблицы проверок с примером Flask. Функция log_request выводит время, метод и путь в консоль.

## Код сервера

Файл `lab3-routing-params/example.py`:

```python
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
```

## Запуск

Из корня проекта (с активным окружением):

```powershell
python lab3-routing-params/example.py
```

![Рисунок 2 - Запуск сервера example.py](screenshots/cities-start.png)

*Рисунок 2 - Запуск сервера example.py*

## Проверка запросов в Postman

| № | Запрос | Код HTTP |
|---|---|---|
| 1 | `GET /cities` | 200 |
| 2 | `GET /cities/1` | 200 |
| 3 | `GET /cities/999` | 404 |
| 4 | `GET /cities/abc` | 400 |
| 5 | `GET /cities/1/area` | 200 |
| 6 | `GET /countries/Россия/cities` | 200 |
| 7 | `GET /cities?search=Москва` | 200 |
| 8 | `GET /cities?sort=population&order=desc` | 200 |
| 9 | `GET /cities?page=1&limit=2` | 200 |
| 10 | `GET /cities/1/details` | 200 |
| 11 | `GET /countries/Россия/cities/1` | 200 |
| 12 | `GET /anything-else` | 404 |
| 13 | `GET /cities/search?search=Москва` | 200 |
| 14 | `GET /cities/search?sort=wrong` | 400 |
| 15 | `GET /cities/search?limit=101` | 400 |

### 01 All Cities

`GET /cities`. Код ответа: **200**. Получен список из пяти городов (count = 5).

![Рисунок 3 - 01 All Cities](screenshots/cities-01-all-cities.png)

*Рисунок 3 - 01 All Cities*

### 02 City by ID

`GET /cities/1`. Код ответа: **200**. Получены данные Москвы с ID 1.

![Рисунок 4 - 02 City by ID](screenshots/cities-02-city-by-id.png)

*Рисунок 4 - 02 City by ID*

### 03 City Not Found

`GET /cities/999`. Код ответа: **404**. Город с ID 999 не найден.

![Рисунок 5 - 03 City Not Found](screenshots/cities-03-city-not-found.png)

*Рисунок 5 - 03 City Not Found*

### 04 Invalid City ID

`GET /cities/abc`. Код ответа: **400**. Нечисловой ID abc отклонён.

![Рисунок 6 - 04 Invalid City ID](screenshots/cities-04-invalid-city-id.png)

*Рисунок 6 - 04 Invalid City ID*

### 05 City Area

`GET /cities/1/area`. Код ответа: **200**. Получена площадь Москвы: 2561 км² (учебные данные).

![Рисунок 7 - 05 City Area](screenshots/cities-05-city-area.png)

*Рисунок 7 - 05 City Area*

### 06 Cities by Country

`GET /countries/Россия/cities`. Код ответа: **200**. Получен список пяти городов России.

![Рисунок 8 - 06 Cities by Country](screenshots/cities-06-cities-by-country.png)

*Рисунок 8 - 06 Cities by Country*

### 07 Search Cities

`GET /cities?search=Москва`. Код ответа: **200**. Поиск по названию вернул Москву.

![Рисунок 9 - 07 Search Cities](screenshots/cities-07-search-cities.png)

*Рисунок 9 - 07 Search Cities*

### 08 Sort Cities

`GET /cities?sort=population&order=desc`. Код ответа: **200**. Города расположены по убыванию численности населения.

![Рисунок 10 - 08 Sort Cities](screenshots/cities-08-sort-cities.png)

*Рисунок 10 - 08 Sort Cities*

### 09 Cities Page 1

`GET /cities?page=1&limit=2`. Код ответа: **200**. На первой странице два города, всего пять записей и три страницы.

![Рисунок 11 - 09 Cities Page 1](screenshots/cities-09-cities-page-1.png)

*Рисунок 11 - 09 Cities Page 1*

### 10 City Details

`GET /cities/1/details`. Код ответа: **200**. Получены данные города, учебный список районов и достопримечательностей.

![Рисунок 12 - 10 City Details](screenshots/cities-10-city-details.png)

*Рисунок 12 - 10 City Details*

### 11 City in Country

`GET /countries/Россия/cities/1`. Код ответа: **200**. Получен город с ID 1 в указанной стране.

![Рисунок 13 - 11 City in Country](screenshots/cities-11-city-in-country.png)

*Рисунок 13 - 11 City in Country*

### 12 Route Not Found

`GET /anything-else`. Код ответа: **404**. Неизвестный маршрут обработан с кодом 404.

![Рисунок 14 - 12 Route Not Found](screenshots/cities-12-route-not-found.png)

*Рисунок 14 - 12 Route Not Found*

### 13 Search Route

`GET /cities/search?search=Москва`. Код ответа: **200**. Поиск через отдельный маршрут /cities/search вернул Москву.

![Рисунок 15 - 13 Search Route](screenshots/cities-13-search-route.png)

*Рисунок 15 - 13 Search Route*

### 14 Invalid Sort

`GET /cities/search?sort=wrong`. Код ответа: **400**. Поле wrong отсутствует в списке разрешённых полей сортировки.

![Рисунок 16 - 14 Invalid Sort](screenshots/cities-14-invalid-sort.png)

*Рисунок 16 - 14 Invalid Sort*

### 15 Invalid Limit

`GET /cities/search?limit=101`. Код ответа: **400**. Значение limit = 101 превышает допустимый максимум 100.

![Рисунок 17 - 15 Invalid Limit](screenshots/cities-15-invalid-limit.png)

*Рисунок 17 - 15 Invalid Limit*

# Выполнение индивидуального задания

Индивидуальное задание: вариант 6, средний уровень. Использованы данные пяти студентов из предыдущей работы, добавлен словарь оценок. Реализованы четыре основных GET-маршрута, поиск, сортировка, фильтрация по group и course, пагинация и проверка параметров. В отличие от второй работы, основной акцент сделан на чтении данных и маршрутизации, а не на изменении коллекции.

## Код сервера

Файл `lab3-routing-params/app.py`:

```python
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
```

## Запуск

Из корня проекта (с активным окружением):

```powershell
python lab3-routing-params/app.py
```

![Рисунок 18 - Запуск сервера app.py](screenshots/students-start.png)

*Рисунок 18 - Запуск сервера app.py*

## Проверка запросов в Postman

| № | Запрос | Код HTTP |
|---|---|---|
| 1 | `GET /students` | 200 |
| 2 | `GET /students/1` | 200 |
| 3 | `GET /students/1/grades` | 200 |
| 4 | `GET /groups/ПИЖ-1/students` | 200 |
| 5 | `GET /students/abc` | 400 |
| 6 | `GET /students/999` | 404 |
| 7 | `GET /students?search=Иван` | 200 |
| 8 | `GET /students?sort=avg_grade&order=desc` | 200 |
| 9 | `GET /students?page=1&limit=2` | 200 |
| 10 | `GET /students?page=2&limit=2` | 200 |
| 11 | `GET /students?filter=group:ПИЖ-1` | 200 |
| 12 | `GET /students?filter=course:2` | 200 |
| 13 | `GET /students?sort=course` | 400 |
| 14 | `GET /students?order=wrong` | 400 |
| 15 | `GET /students?page=0` | 400 |
| 16 | `GET /students?limit=101` | 400 |
| 17 | `GET /students?filter=course:abc` | 400 |
| 18 | `GET /students?page=abc` | 400 |
| 19 | `GET /unknown` | 404 |

### 01 All Students

`GET /students`. Код ответа: **200**. Получен список из пяти студентов, limit = 10, page = 1, totalPages = 1.

![Рисунок 19 - 01 All Students](screenshots/students-01-all-students.png)

*Рисунок 19 - 01 All Students*

### 02 Student by ID

`GET /students/1`. Код ответа: **200**. Получены сведения об Иванове Иване с ID 1.

![Рисунок 20 - 02 Student by ID](screenshots/students-02-student-by-id.png)

*Рисунок 20 - 02 Student by ID*

### 03 Student Grades

`GET /students/1/grades`. Код ответа: **200**. Получены десять оценок Иванова Ивана и средний балл 4.3.

![Рисунок 21 - 03 Student Grades](screenshots/students-03-student-grades.png)

*Рисунок 21 - 03 Student Grades*

### 04 Students by Group

`GET /groups/ПИЖ-1/students`. Код ответа: **200**. В группе ПИЖ-1 найдены два студента с ID 1 и 3.

![Рисунок 22 - 04 Students by Group](screenshots/students-04-students-by-group.png)

*Рисунок 22 - 04 Students by Group*

### 05 Invalid Student ID

`GET /students/abc`. Код ответа: **400**. Нечисловой ID abc отклонён.

![Рисунок 23 - 05 Invalid Student ID](screenshots/students-05-invalid-student-id.png)

*Рисунок 23 - 05 Invalid Student ID*

### 06 Student Not Found

`GET /students/999`. Код ответа: **404**. Студент с ID 999 не найден.

![Рисунок 24 - 06 Student Not Found](screenshots/students-06-student-not-found.png)

*Рисунок 24 - 06 Student Not Found*

### 07 Search Students

`GET /students?search=Иван`. Код ответа: **200**. Поиск по подстроке «Иван» вернул одну запись.

![Рисунок 25 - 07 Search Students](screenshots/students-07-search-students.png)

*Рисунок 25 - 07 Search Students*

### 08 Sort Students

`GET /students?sort=avg_grade&order=desc`. Код ответа: **200**. Средние баллы отсортированы по убыванию: 4.9, 4.3, 4.1, 3.8, 3.5.

![Рисунок 26 - 08 Sort Students](screenshots/students-08-sort-students.png)

*Рисунок 26 - 08 Sort Students*

### 09 Students Page 1

`GET /students?page=1&limit=2`. Код ответа: **200**. Первая страница содержит ID 1 и 2, totalPages = 3.

![Рисунок 27 - 09 Students Page 1](screenshots/students-09-students-page-1.png)

*Рисунок 27 - 09 Students Page 1*

### 10 Students Page 2

`GET /students?page=2&limit=2`. Код ответа: **200**. Вторая страница содержит ID 3 и 4, totalPages = 3.

![Рисунок 28 - 10 Students Page 2](screenshots/students-10-students-page-2.png)

*Рисунок 28 - 10 Students Page 2*

### 11 Filter by Group

`GET /students?filter=group:ПИЖ-1`. Код ответа: **200**. Фильтр group:ПИЖ-1 вернул ID 1 и 3.

![Рисунок 29 - 11 Filter by Group](screenshots/students-11-filter-by-group.png)

*Рисунок 29 - 11 Filter by Group*

### 12 Filter by Course

`GET /students?filter=course:2`. Код ответа: **200**. Фильтр course:2 вернул ID 2 и 5.

![Рисунок 30 - 12 Filter by Course](screenshots/students-12-filter-by-course.png)

*Рисунок 30 - 12 Filter by Course*

### 13 Invalid Sort

`GET /students?sort=course`. Код ответа: **400**. Поле course отсутствует в белом списке сортировки id, name, avg_grade.

![Рисунок 31 - 13 Invalid Sort](screenshots/students-13-invalid-sort.png)

*Рисунок 31 - 13 Invalid Sort*

### 14 Invalid Order

`GET /students?order=wrong`. Код ответа: **400**. Значение wrong для order отклонено: допустимы asc и desc.

![Рисунок 32 - 14 Invalid Order](screenshots/students-14-invalid-order.png)

*Рисунок 32 - 14 Invalid Order*

### 15 Invalid Page

`GET /students?page=0`. Код ответа: **400**. Номер страницы 0 недопустим.

![Рисунок 33 - 15 Invalid Page](screenshots/students-15-invalid-page.png)

*Рисунок 33 - 15 Invalid Page*

### 16 Invalid Limit

`GET /students?limit=101`. Код ответа: **400**. Лимит 101 превышает допустимый максимум.

![Рисунок 34 - 16 Invalid Limit](screenshots/students-16-invalid-limit.png)

*Рисунок 34 - 16 Invalid Limit*

### 17 Invalid Filter

`GET /students?filter=course:abc`. Код ответа: **400**. Значение abc для курса не является целым числом.

![Рисунок 35 - 17 Invalid Filter](screenshots/students-17-invalid-filter.png)

*Рисунок 35 - 17 Invalid Filter*

### 18 Invalid Numeric Parameter

`GET /students?page=abc`. Код ответа: **400**. Значение abc для page не является целым числом.

![Рисунок 36 - 18 Invalid Numeric Parameter](screenshots/students-18-invalid-numeric-parameter.png)

*Рисунок 36 - 18 Invalid Numeric Parameter*

### 19 Unknown Route

`GET /unknown`. Код ответа: **404**. Неизвестный маршрут /unknown обработан с кодом 404.

![Рисунок 37 - 19 Unknown Route](screenshots/students-19-unknown-route.png)

*Рисунок 37 - 19 Unknown Route*

# Контрольные вопросы (средний уровень)

**1. Как получить query-параметры во Flask? Чем они отличаются от параметров пути?**

Через request.args.get("search"). Параметры пути передаются в аргументы функции-обработчика, например student_id из /students/1.

**2. Как задать значение по умолчанию для query-параметра?**

Вторым аргументом request.args.get(): request.args.get("order", "asc"). Если параметр не передан, используется asc.

**3. Как реализовать поиск по подстроке?**

Получить search из request.args, привести строку поиска и имя студента к нижнему регистру и проверить вхождение с помощью in.

**4. Как реализовать пагинацию с подсчётом общего количества страниц?**

Вычислить start = (page - 1) * limit, выбрать result[start:start + limit]. Число страниц: (total + limit - 1) // limit, где total - количество записей до разбиения.

**5. Как валидировать query-параметры?**

Проверять преобразование чисел через int() и try/except ValueError, допустимые диапазоны и списки значений. При неверном параметре возвращать JSON с сообщением об ошибке и кодом 400.

**6. Как ограничить максимальное значение limit?**

Проверить условие 1 <= limit <= 100. При выходе за диапазон вернуть 400 Bad Request.

**7. Как использовать белый список полей для сортировки?**

Проверить, входит ли sort в список id, name, avg_grade. Только после проверки вызвать result.sort(key=lambda student: student[sort], reverse=(order == "desc")).

**8. Что произойдёт при повторении query-параметра?**

request.args.get() возвращает первое значение; для получения всех значений используется request.args.getlist(). В данном API используется один фильтр field:value.

# Вывод

В ходе работы реализованы два Flask-приложения с параметрами пути, вложенными маршрутами и query-параметрами. Проверены 34 запроса через Postman: 15 для практического примера и 19 для индивидуального задания. Получены ожидаемые коды 200, 400 и 404. Для корректной обработки нечислового ID использовано явное преобразование в int; для пагинации добавлен подсчёт totalPages. Данные являются учебными и хранятся в памяти приложения.

# Список использованных источников

- Методические указания к лабораторной работе № 3 «Маршрутизация, параметры пути и query-параметры».

- Flask, Quickstart: https://flask.palletsprojects.com/en/stable/quickstart/

- Flask, API: https://flask.palletsprojects.com/en/stable/api/

- Postman Learning Center: https://learning.postman.com/

- MDN, HTTP response status codes: https://developer.mozilla.org/en-US/docs/Web/HTTP/Reference/Status
