import sqlite3

conn = sqlite3.connect("lab4.db")
cursor = conn.cursor()

# Подготовка к повторному запуску
cursor.execute("DROP TABLE IF EXISTS cities")

# Создание таблицы
cursor.execute("""
    CREATE TABLE cities (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        name TEXT NOT NULL,
        population INTEGER,
        country TEXT DEFAULT 'Россия',
        area REAL
    )
""")

print("Таблица cities создана")

# Добавление данных
cities = [
    ("Москва", 13000000, "Россия", 2561),
    ("Санкт-Петербург", 5600000, "Россия", 1439),
    ("Новосибирск", 1600000, "Россия", 505),
    ("Екатеринбург", 1500000, "Россия", 1112),
    ("Казань", 1250000, "Россия", 425),
    ("Алматы", 2000000, "Казахстан", 682)
]

cursor.executemany("""
    INSERT INTO cities (name, population, country, area)
    VALUES (?, ?, ?, ?)
""", cities)

print("Данные добавлены")

# Получение всех записей
print("\n--- Все города ---")

cursor.execute("SELECT * FROM cities")

for row in cursor.fetchall():
    print(row)

# Фильтрация
print("\n--- Города с населением больше 1.5 млн ---")

cursor.execute(
    "SELECT * FROM cities WHERE population > ?",
    (1500000,)
)

for row in cursor.fetchall():
    print(row)

# Сортировка
print("\n--- Сортировка по убыванию населения ---")

cursor.execute(
    "SELECT * FROM cities ORDER BY population DESC"
)

for row in cursor.fetchall():
    print(row)

# Ограничение выборки
print("\n--- Первые 3 города ---")

cursor.execute("SELECT * FROM cities ORDER BY id LIMIT 3")

for row in cursor.fetchall():
    print(row)

# Обновление записи
cursor.execute(
    "UPDATE cities SET population = ? WHERE id = ?",
    (13500000, 1)
)

print("\nГород с id=1 обновлён")

# Удаление записи
cursor.execute("DELETE FROM cities WHERE id = ?", (6,))

print("Город с id=6 удалён")

# Агрегатные функции
print("\n--- Статистика ---")

cursor.execute("""
    SELECT
        COUNT(*),
        SUM(population),
        AVG(population),
        MAX(population),
        MIN(population)
    FROM cities
""")

print(cursor.fetchone())

# Поиск по подстроке
print("\n--- Поиск по подстроке 'бург' ---")

cursor.execute(
    "SELECT * FROM cities WHERE name LIKE ?",
    ("%бург%",)
)

for row in cursor.fetchall():
    print(row)

conn.commit()
conn.close()
