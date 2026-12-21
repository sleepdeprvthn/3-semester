import sqlite3

conn = sqlite3.connect("lab4.db")
cursor = conn.cursor()

# Подготовка к повторному запуску
cursor.execute("DROP TABLE IF EXISTS students")

# Создание таблицы
cursor.execute("""
    CREATE TABLE students (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        name TEXT NOT NULL,
        "group" TEXT NOT NULL,
        avg_grade REAL NOT NULL
    )
""")

print("Таблица students создана")

# Добавление студентов
students = [
    ("Иванов Иван", "ПИЖ-1", 4.3),
    ("Петров Пётр", "ПИЖ-2", 3.8),
    ("Сидоров Алексей", "ПИЖ-1", 4.9),
    ("Смирнов Дмитрий", "ПИЖ-3", 4.1),
    ("Кузнецов Максим", "ПИЖ-2", 3.5),
    ("Орлов Андрей", "ПИЖ-3", 4.6)
]

cursor.executemany("""
    INSERT INTO students (name, "group", avg_grade)
    VALUES (?, ?, ?)
""", students)

print("Добавлено студентов:", cursor.rowcount)


# Функция выполнения и вывода запросов
def show(title, query, params=()):
    print("\n--- " + title + " ---")
    cursor.execute(query, params)

    for row in cursor.fetchall():
        print(row)


# Получение всех студентов
show(
    "Все студенты",
    "SELECT * FROM students"
)

# Фильтрация
show(
    "Студенты со средним баллом выше 4",
    "SELECT * FROM students WHERE avg_grade > ?",
    (4,)
)

# Обновление записи
cursor.execute(
    "UPDATE students SET avg_grade = ? WHERE id = ?",
    (4.7, 1)
)

show(
    "Студент после обновления",
    "SELECT * FROM students WHERE id = ?",
    (1,)
)

# Удаление записи
cursor.execute(
    "DELETE FROM students WHERE id = ?",
    (6,)
)

print("\nУдалено студентов:", cursor.rowcount)

show(
    "Студенты после удаления",
    "SELECT * FROM students"
)

# Сортировка по имени
show(
    "Сортировка по имени ASC",
    "SELECT * FROM students ORDER BY name ASC"
)

show(
    "Сортировка по имени DESC",
    "SELECT * FROM students ORDER BY name DESC"
)

# Сортировка по среднему баллу
show(
    "Сортировка по среднему баллу ASC",
    "SELECT * FROM students ORDER BY avg_grade ASC"
)

show(
    "Сортировка по среднему баллу DESC",
    "SELECT * FROM students ORDER BY avg_grade DESC"
)

# Пагинация
show(
    "Страница 1",
    "SELECT * FROM students ORDER BY id LIMIT 3 OFFSET 0"
)

show(
    "Страница 2",
    "SELECT * FROM students ORDER BY id LIMIT 3 OFFSET 3"
)

# Поиск по подстроке
show(
    "Поиск по имени",
    "SELECT * FROM students WHERE name LIKE ?",
    ("%Иван%",)
)

# Фильтрация по диапазону
show(
    "Средний балл от 4 до 5",
    "SELECT * FROM students WHERE avg_grade BETWEEN ? AND ?",
    (4, 5)
)

# Фильтрация по списку значений
show(
    "Студенты групп ПИЖ-1 и ПИЖ-2",
    'SELECT * FROM students WHERE "group" IN (?, ?)',
    ("ПИЖ-1", "ПИЖ-2")
)

# Агрегатные функции
show(
    "Количество, среднее, максимум, минимум, сумма",
    """
    SELECT
        COUNT(*),
        ROUND(AVG(avg_grade), 2),
        MAX(avg_grade),
        MIN(avg_grade),
        SUM(avg_grade)
    FROM students
    """
)

# Группировка
show(
    "Статистика по группам",
    """
    SELECT
        "group",
        COUNT(*),
        ROUND(AVG(avg_grade), 2)
    FROM students
    GROUP BY "group"
    """
)

conn.commit()
conn.close()
