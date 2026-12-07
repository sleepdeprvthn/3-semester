<div align="center">

МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ РОССИЙСКОЙ ФЕДЕРАЦИИ

Федеральное государственное автономное образовательное учреждение высшего образования

«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»

Институт перспективной инженерии

Департамент цифровых робототехнических систем и электроники

**ОТЧЁТ ПО ЛАБОРАТОРНОЙ РАБОТЕ № 2**

Тема: HTTP-методы: обработка GET, POST, PUT, DELETE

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

Освоить обработку HTTP-методов GET, POST, PUT и DELETE в Flask, реализовать CRUD-операции над коллекциями объектов в памяти сервера, научиться возвращать корректные коды состояния HTTP и проверять работу API с помощью Postman.

# Теоретическое обоснование

CRUD объединяет четыре основные операции над данными: Create (создание), Read (чтение), Update (обновление), Delete (удаление). В HTTP API этим операциям соответствуют POST, GET, PUT и DELETE. Эндпоинт определяется сочетанием HTTP-метода и маршрута. Клиент отправляет запрос, сервер выполняет нужную операцию и формирует ответ.

В Flask маршруты определяются декоратором @app.route. Для получения JSON из тела запроса используется request.get_json(), для формирования JSON-ответа — jsonify(). Query-параметры передаются через URL и читаются с помощью request.args.get(). В этой работе данные хранятся в списках словарей Python, поэтому при перезапуске процесса возвращаются к исходному состоянию.

Коды состояния отражают результат запроса: 200 OK — успешное чтение или обновление, 201 Created — создание ресурса, 204 No Content — успешное удаление без тела ответа, 400 Bad Request — некорректные данные, 404 Not Found — ресурс не найден. В практическом примере DELETE адаптирован к коду 204 вместо 200 из примера методички; для среднего уровня код 204 прямо предусмотрен заданием.

# Подготовка проекта

Проект создан в PyCharm с виртуальным окружением Python. Зависимости перечислены в requirements.txt. Практический пример находится в lab2-crud/example.py, индивидуальное задание — в lab2-crud/app.py.

Для воспроизведения работы из корня проекта в Windows PowerShell можно использовать команды ниже. Сначала создаётся виртуальное окружение и устанавливаются зависимости. Затем запускается нужный файл. При возникновении ошибки доступа к сокету на порту 3000 был выбран порт 5000. Для проверки запросов использовался Postman в локальном режиме, а GET также проверялся в браузере.

```powershell
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements.txt
.\.venv\Scripts\python.exe lab2-crud/example.py
```

Первый сервер нужно остановить (Ctrl + C или Stop в PyCharm), прежде чем запускать второй:

```powershell
.\.venv\Scripts\python.exe lab2-crud/app.py
```

Серверы используют один и тот же порт. JSON-файлы коллекций импортируются в Postman через Import. Для воспроизведения исходных результатов поиска, сортировки и пагинации нужно заново запустить app.py после CRUD-проверок.

# Выполнение практического примера

Практический пример реализует операции над товарами. Каждый товар имеет id, name, price и quantity. Исходно в списке три объекта, идентификатор следующего товара равен 4. При POST и PUT проверяется наличие name и price, quantity при отсутствии получает значение 0. Для отсутствующего id возвращается 404.

Исходный код [`lab2-crud/example.py`](lab2-crud/example.py):

```python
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
```

### Запуск сервера практического примера

В PyCharm был запущен файл example.py. Сервер Flask работает на http://127.0.0.1:5000 в режиме отладки.

![Рисунок 1 - Запуск сервера практического примера](screenshots/example-start.png)

*Рисунок 1 - Запуск сервера практического примера*

### Получение списка товаров в браузере

GET /items: браузер отображает JSON со списком из трёх исходных товаров и полем count, равным 3.

![Рисунок 2 - Получение списка товаров в браузере](screenshots/items-browser-list.png)

*Рисунок 2 - Получение списка товаров в браузере*

### Получение товара по идентификатору

GET /items/2: получены данные товара с id 2, ценой 200 и количеством 3.

![Рисунок 3 - Получение товара по идентификатору](screenshots/items-get-by-id.png)

*Рисунок 3 - Получение товара по идентификатору*

### Получение несуществующего товара

GET /items/999: сервер возвращает 404 и сообщение «Элемент не найден».

![Рисунок 4 - Получение несуществующего товара](screenshots/items-get-not-found.png)

*Рисунок 4 - Получение несуществующего товара*

### Получение списка товаров в Postman

В локальном режиме Postman выполнен GET /items. Статус 200 OK, count = 3. Для остальных методов используется тот же адрес сервера.

![Рисунок 5 - Получение списка товаров в Postman](screenshots/items-get-postman.png)

*Рисунок 5 - Получение списка товаров в Postman*

### Создание нового товара

POST /items: в Body (raw, JSON) переданы name = «Новый товар», price = 500, quantity = 7. Сервер вернул 201 Created и объект с id 4.

![Рисунок 6 - Создание нового товара](screenshots/items-post.png)

*Рисунок 6 - Создание нового товара*

### Список товаров после создания

Повторный GET /items вернул 200 OK, count = 4, включая созданный товар с id 4.

![Рисунок 7 - Список товаров после создания](screenshots/items-after-post.png)

*Рисунок 7 - Список товаров после создания*

### Обновление товара

PUT /items/2: переданы name = «Обновлённый товар», price = 750, quantity = 15. Ответ 200 OK содержит обновлённый объект.

![Рисунок 8 - Обновление товара](screenshots/items-put.png)

*Рисунок 8 - Обновление товара*

### Удаление товара

DELETE /items/3: сервер вернул 204 No Content. Тело ответа отсутствует.

![Рисунок 9 - Удаление товара](screenshots/items-delete.png)

*Рисунок 9 - Удаление товара*

### Проверка списка после удаления

Повторный GET /items вернул 200 OK и count = 2. Между этапами сервер перезапускался, поэтому состояние списка в памяти не сохранялось.

![Рисунок 10 - Проверка списка после удаления](screenshots/items-after-delete.png)

*Рисунок 10 - Проверка списка после удаления*

### Проверка обязательных полей товара

POST /items с именем «Тестовый товар», но без price, вернул 400 Bad Request и сообщение об обязательных полях.

![Рисунок 11 - Проверка обязательных полей товара](screenshots/items-post-invalid.png)

*Рисунок 11 - Проверка обязательных полей товара*

### Обновление отсутствующего товара

PUT /items/999 с данными товара вернул 404 Not Found и сообщение «Элемент не найден».

![Рисунок 12 - Обновление отсутствующего товара](screenshots/items-put-not-found.png)

*Рисунок 12 - Обновление отсутствующего товара*

### Удаление отсутствующего товара

DELETE /items/999 вернул 404 Not Found и сообщение «Элемент не найден».

![Рисунок 13 - Удаление отсутствующего товара](screenshots/items-delete-not-found.png)

*Рисунок 13 - Удаление отсутствующего товара*

# Выполнение индивидуального задания

Вариант 6, комплект 2 (средний уровень): сущность «Студенты». Объект содержит id, name, group, course и avg_grade. Реализованы пять CRUD-эндпоинтов, валидация, поиск по имени, сортировка и пагинация. Проверка обязательных полей и типов выполняется функцией validate_student. Выбранные в реализации ограничения: курс — целое число от 1 до 6, средний балл — число от 2 до 5; имя и группа — непустые строки. Значения id назначаются автоматически через next_id.

В get_students() исходный список копируется, затем последовательно применяются поиск без учёта регистра, сортировка по одному из допустимых полей и пагинация. По умолчанию order = asc, page = 1, limit = 10. Поле count показывает общее число записей после поиска, до пагинации, а items содержит записи текущей страницы. Неверные параметры сортировки и пагинации возвращают 400.

Исходный код [`lab2-crud/app.py`](lab2-crud/app.py):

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
```

### Запуск сервера индивидуального задания

После остановки example.py был запущен app.py на том же порту 5000. Исходный список содержит пять студентов.

![Рисунок 14 - Запуск сервера индивидуального задания](screenshots/students-start.png)

*Рисунок 14 - Запуск сервера индивидуального задания*

### Получение списка студентов

GET /students вернул 200 OK и пять исходных записей. Этот тест выполнен до добавления параметров поиска и пагинации.

![Рисунок 15 - Получение списка студентов](screenshots/students-get.png)

*Рисунок 15 - Получение списка студентов*

### Получение студента по идентификатору

GET /students/2 вернул 200 OK: Петров Пётр, группа ПИЖ-2, курс 2, средний балл 3.8.

![Рисунок 16 - Получение студента по идентификатору](screenshots/students-get-by-id.png)

*Рисунок 16 - Получение студента по идентификатору*

### Получение отсутствующего студента

GET /students/999 вернул 404 Not Found с сообщением «Студент не найден».

![Рисунок 17 - Получение отсутствующего студента](screenshots/students-get-not-found.png)

*Рисунок 17 - Получение отсутствующего студента*

### Добавление студента

POST /students: переданы имя Орлов Андрей, группа ПИЖ-2, курс 2, средний балл 4.7. Ответ 201 Created, id = 6.

![Рисунок 18 - Добавление студента](screenshots/students-post.png)

*Рисунок 18 - Добавление студента*

### Обновление студента

PUT /students/2: у Петрова Петра изменены группа на ПИЖ-3, курс на 3 и средний балл на 4.5. Ответ 200 OK.

![Рисунок 19 - Обновление студента](screenshots/students-put.png)

*Рисунок 19 - Обновление студента*

### Удаление студента

DELETE /students/3 вернул 204 No Content, тело ответа отсутствует.

![Рисунок 20 - Удаление студента](screenshots/students-delete.png)

*Рисунок 20 - Удаление студента*

### Список после выполнения CRUD

GET /students подтвердил изменения: запись с id 3 отсутствует, запись с id 2 обновлена, добавлен студент с id 6. Количество записей равно пяти.

![Рисунок 21 - Список после выполнения CRUD](screenshots/students-after-crud.png)

*Рисунок 21 - Список после выполнения CRUD*

### Поиск студентов по имени

После дополнения get_students() и перезапуска сервера выполнен GET /students?search=Иван. Ответ 200 OK, count = 1, найден Иванов Иван.

![Рисунок 22 - Поиск студентов по имени](screenshots/students-search.png)

*Рисунок 22 - Поиск студентов по имени*

### Сортировка студентов по среднему баллу

GET /students?sort=avg_grade&order=desc вернул 200 OK. Средние баллы расположены по убыванию: 4.9, 4.3, 4.1, 3.8, 3.5.

![Рисунок 23 - Сортировка студентов по среднему баллу](screenshots/students-sort.png)

*Рисунок 23 - Сортировка студентов по среднему баллу*

### Первая страница списка студентов

GET /students?page=1&limit=2 вернул две записи с id 1 и 2. Поле count = 5 показывает общее количество найденных студентов до разбиения на страницы.

![Рисунок 24 - Первая страница списка студентов](screenshots/students-page-1.png)

*Рисунок 24 - Первая страница списка студентов*

### Вторая страница списка студентов

GET /students?page=2&limit=2 вернул 200 OK и записи с id 3 и 4. Поля page и limit равны 2.

![Рисунок 25 - Вторая страница списка студентов](screenshots/students-page-2.png)

*Рисунок 25 - Вторая страница списка студентов*

### Проверка отсутствия обязательного поля

POST /students без group вернул 400 Bad Request и сообщение «Поле group обязательно».

![Рисунок 26 - Проверка отсутствия обязательного поля](screenshots/students-missing-field.png)

*Рисунок 26 - Проверка отсутствия обязательного поля*

### Проверка типа поля course

POST /students со строкой «второй» вместо целого числа в course вернул 400 Bad Request. Сервер указал допустимый тип и диапазон курса.

![Рисунок 27 - Проверка типа поля course](screenshots/students-invalid-type.png)

*Рисунок 27 - Проверка типа поля course*

### Проверка допустимого среднего балла

POST /students со значением avg_grade = 10 вернул 400 Bad Request. Допустимый диапазон среднего балла в реализации составляет от 2 до 5.

![Рисунок 28 - Проверка допустимого среднего балла](screenshots/students-invalid-grade.png)

*Рисунок 28 - Проверка допустимого среднего балла*

### Проверка некорректной пагинации

GET /students?page=0&limit=2 вернул 400 Bad Request: page и limit должны быть больше нуля.

![Рисунок 29 - Проверка некорректной пагинации](screenshots/students-invalid-page.png)

*Рисунок 29 - Проверка некорректной пагинации*

### Проверка валидации при обновлении

PUT /students/2 со средним баллом 10 вернул 400 Bad Request. Некорректные данные не были записаны.

![Рисунок 30 - Проверка валидации при обновлении](screenshots/students-put-invalid.png)

*Рисунок 30 - Проверка валидации при обновлении*

### Обновление отсутствующего студента

PUT /students/999 вернул 404 Not Found. Существование записи проверяется до валидации тела запроса.

![Рисунок 31 - Обновление отсутствующего студента](screenshots/students-put-not-found.png)

*Рисунок 31 - Обновление отсутствующего студента*

### Удаление отсутствующего студента

DELETE /students/999 вернул 404 Not Found и сообщение «Студент не найден».

![Рисунок 32 - Удаление отсутствующего студента](screenshots/students-delete-not-found.png)

*Рисунок 32 - Удаление отсутствующего студента*

# Коллекции Postman

Файлы для импорта:

- [Lab2 CRUD API](Lab2%20CRUD%20API.postman_collection.json)
- [Lab2 Students API](Lab2%20Students%20API.postman_collection.json)

Запросы с ошибками намеренно отправляют неверные данные или используют несуществующий идентификатор. Повторный DELETE ранее удалённого объекта вернёт 404.

### Итоговые коллекции Postman

После тестирования запросы были организованы в две коллекции и импортированы в Postman: 9 запросов для товаров и 17 для студентов. На скриншоте показана структура коллекций после импорта, а не новый прогон запросов.

![Рисунок 33 - Итоговые коллекции Postman](screenshots/postman-collections.png)

*Рисунок 33 - Итоговые коллекции Postman*

# Контрольные вопросы (средний уровень)

**1. В чём разница между PUT и PATCH?**

PUT в данной работе полностью обновляет редактируемые поля объекта, а PATCH предназначен для частичного обновления. Идентификатор сохраняется.

**2. Как реализовать поиск по коллекции (query-параметр search)?**

Получить search из request.args, сравнить его со значением поля name без учёта регистра и сформировать список подходящих объектов.

**3. Как реализовать сортировку по полю?**

Получить sort и order, проверить допустимость значений, отсортировать копию списка методом sort с ключом lambda student: student[sort]. Для убывания установить reverse=True.

**4. Как реализовать пагинацию (постраничный вывод)?**

Получить page и limit, проверить, что они положительные целые числа. Вычислить start = (page - 1) * limit и end = start + limit, затем вернуть срез result[start:end].

**5. Как валидировать входные данные?**

Проверить, что тело является JSON-объектом, содержит обязательные поля, а значения соответствуют допустимым типам и диапазонам. В программе это делает validate_student().

**6. Какие коды ответов используются при ошибках валидации?**

Для некорректных данных возвращается 400 Bad Request. Для отсутствующей записи используется 404 Not Found.

**7. Как вернуть 204 No Content при DELETE?**

После удаления объекта вернуть пустое тело и код состояния: return "", 204.

**8. Как избежать дублирования ID при создании новых элементов?**

Хранить счётчик next_id, присваивать его значение новому объекту и увеличивать на единицу после добавления. В рамках одного запуска учебного сервера удаление записи не уменьшает счётчик.

# Вывод

В ходе лабораторной работы реализованы два REST-подобных API на Flask: для товаров и студентов. Выполнены CRUD-операции, обработка ошибок 400 и 404, валидация данных, поиск, сортировка и пагинация. Получены ответы 200, 201 и 204 для успешных операций. При выполнении работы возникла проблема запуска на порту 3000, решённая переходом на порт 5000. Запросы проверены в браузере и Postman; после проверки сформированы коллекции для повторного использования. Изучена работа с HTTP-методами, JSON и параметрами запроса. Данные сохраняются только до перезапуска сервера.

# Список использованных источников

1. Методические указания к лабораторной работе № 2 «HTTP-методы: обработка GET, POST, PUT, DELETE» (СКФУ).
2. Документация Flask — https://flask.palletsprojects.com/
3. HTTP-методы (MDN) — https://developer.mozilla.org/ru/docs/Web/HTTP/Methods
4. Коды состояния HTTP (MDN) — https://developer.mozilla.org/ru/docs/Web/HTTP/Status
5. Postman Learning Center — https://learning.postman.com/
