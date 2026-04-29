-- Таблица связки человек-прибор
CREATE TABLE person_device (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    person_id INTEGER NOT NULL,          -- ID пользователя из таблицы Users основной БД
    device_serial TEXT NOT NULL,         -- серийный номер прибора
    issue_date TEXT,                     -- дата выдачи (ISO8601)
    return_date TEXT,                    -- дата возврата (NULL если на руках)
    notes TEXT
);

CREATE INDEX idx_person_device_person ON person_device(person_id);