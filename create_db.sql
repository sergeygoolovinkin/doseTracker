CREATE TABLE 'Users' (
'id' INTEGER NOT NULL  DEFAULT NULL PRIMARY KEY AUTOINCREMENT,
'firstname' TEXT DEFAULT NULL ,
'middlename' TEXT DEFAULT NULL,
'surname' TEXT DEFAULT NULL ,
'sex' INTEGER NOT NULL  DEFAULT 0,
'birthday' TEXT NOT NULL DEFAULT '2020-01-01',
'personalN' TEXT NOT NULL  DEFAULT 'А-0000000',
'militaryN' TEXT NOT NULL  DEFAULT '',
'post' TEXT DEFAULT NULL,
'flightCrew' INTEGER DEFAULT 0,
'class' INTEGER DEFAULT 0,
'comment' TEXT DEFAULT NULL,
'rankId' INTEGER DEFAULT 1,
'groupId' INTEGER DEFAULT 1
);

CREATE TABLE 'Rank' (
'id' INTEGER NOT NULL  PRIMARY KEY AUTOINCREMENT,
'name' TEXT NOT NULL
);

CREATE TABLE 'Groups' (
'id' INTEGER NOT NULL  PRIMARY KEY AUTOINCREMENT,
'pid' INTEGER DEFAULT NULL,
'rid' INTEGER DEFAULT NULL,
'name' TEXT DEFAULT NULL,
'description'  TEXT DEFAULT NULL,
'ro' INTEGER DEFAULT 0
);

CREATE TABLE 'Devices' (
'id' INTEGER NOT NULL  PRIMARY KEY AUTOINCREMENT,
'serial_number' TEXT DEFAULT '',
'typeId' INTEGER DEFAULT 0,
'cuserId' INTEGER DEFAULT 0,
'cusingId' INTEGER DEFAULT 0
);

CREATE TABLE 'DevEvent' (
'id' INTEGER NOT NULL  PRIMARY KEY AUTOINCREMENT,
'userId' INTEGER DEFAULT NULL,
'deviceId' INTEGER DEFAULT NULL,
'event_date' TEXT DEFAULT '',
'event' INTEGER DEFAULT 0,
'value' REAL DEFAULT 0.0,
'channel' INTEGER DEFAULT 0,
'comment' TEXT DEFAULT '',
'usingId' INTEGER DEFAULT 0
);

CREATE TABLE 'Admin' (
'version' TEXT DEFAULT '1.00',
'military_number' TEXT DEFAULT '',
'complect_number' TEXT DEFAULT '',
'pasword' TEXT DEFAULT '0000'
);

INSERT INTO 'Rank' ('name') VALUES ('Рядовой');
INSERT INTO 'Rank' ('name') VALUES ('Ефрейтор');
INSERT INTO 'Rank' ('name') VALUES ('Младший сержант');
INSERT INTO 'Rank' ('name') VALUES ('Сержант');
INSERT INTO 'Rank' ('name') VALUES ('Старший сержант');
INSERT INTO 'Rank' ('name') VALUES ('Старшина');
INSERT INTO 'Rank' ('name') VALUES ('Прапорщик');
INSERT INTO 'Rank' ('name') VALUES ('Старший прапорщик');
INSERT INTO 'Rank' ('name') VALUES ('Младший лейтенант');
INSERT INTO 'Rank' ('name') VALUES ('Лейтенант');
INSERT INTO 'Rank' ('name') VALUES ('Старший лейтенант');
INSERT INTO 'Rank' ('name') VALUES ('Капитан');
INSERT INTO 'Rank' ('name') VALUES ('Майор');
INSERT INTO 'Rank' ('name') VALUES ('Подполковник');
INSERT INTO 'Rank' ('name') VALUES ('Полковник');
INSERT INTO 'Rank' ('name') VALUES ('Генерал-майор');
INSERT INTO 'Rank' ('name') VALUES ('Генерал-лейтенант');
INSERT INTO 'Rank' ('name') VALUES ('Генерал-полковник');
INSERT INTO 'Rank' ('name') VALUES ('Генерал армии');
INSERT INTO 'Rank' ('name') VALUES ('Маршал Российской Федерации');

INSERT INTO 'Groups' ('name', 'rid')        VALUES ('Батальон', 1);
INSERT INTO 'Groups' ('name', 'rid', 'pid') VALUES ('Рота', 1, 1);
INSERT INTO 'Groups' ('name', 'rid', 'pid') VALUES ('Взвод 1', 1, 2);
INSERT INTO 'Groups' ('name', 'rid', 'pid') VALUES ('Взвод 2', 2, 2);
INSERT INTO 'Groups' ('name', 'rid', 'pid') VALUES ('Взвод 3', 3, 2);
INSERT INTO 'Groups' ('name', 'rid', 'pid') VALUES ('Отделение 1', 1, 3);
INSERT INTO 'Groups' ('name', 'rid', 'pid') VALUES ('Отделение 2', 2, 3);
INSERT INTO 'Groups' ('name', 'rid', 'pid') VALUES ('Отделение 3', 3, 3);
INSERT INTO 'Groups' ('name', 'rid', 'pid') VALUES ('Отделение 1', 1, 4);
INSERT INTO 'Groups' ('name', 'rid', 'pid') VALUES ('Отделение 2', 2, 4);
INSERT INTO 'Groups' ('name', 'rid', 'pid') VALUES ('Отделение 3', 3, 4);
INSERT INTO 'Groups' ('name', 'rid', 'pid') VALUES ('Отделение 1', 1, 5);
INSERT INTO 'Groups' ('name', 'rid', 'pid') VALUES ('Отделение 2', 2, 5);
INSERT INTO 'Groups' ('name', 'rid', 'pid') VALUES ('Отделение 3', 3, 5);
INSERT INTO 'Groups' ('name', 'rid')        VALUES ('Вне подразделений', 2);

INSERT INTO 'Devices' ('serial_number', 'typeId', 'cuserId', 'cusingId') VALUES ('1000031', 0, 1, 1);
INSERT INTO 'Devices' ('serial_number', 'typeId', 'cuserId', 'cusingId') VALUES ('1000032', 0, 2, 2);
INSERT INTO 'Devices' ('serial_number', 'typeId') VALUES ('1000034', 0);
INSERT INTO 'Devices' ('serial_number', 'typeId') VALUES ('2000001', 1);

INSERT INTO 'Users' ('firstname', 'middlename', 'surname', 'birthday', 'post', 'personalN', 'rankId') VALUES ('Артем', 'Петрович', 'Колобанов', '1976-11-11', 'повар', 'Д-000004', 7);
INSERT INTO 'Users' ('firstname', 'middlename', 'surname', 'birthday', 'post', 'personalN', 'rankId') VALUES ('Виктор', 'Исмаилыч', 'Андропов', '1970-09-21', 'санитар', 'Е-000005', 2);

INSERT INTO 'DevEvent' ('userId', 'deviceId', 'event_date', 'event', 'value', 'channel', 'usingId') VALUES (1, 1, '2020-05-27 18:00:53', 100, 0, 0, 1);
INSERT INTO 'DevEvent' ('userId', 'deviceId', 'event_date', 'event', 'value', 'channel', 'usingId') VALUES (2, 2, '2020-05-27 18:00:53', 100, 0, 0, 2);
INSERT INTO 'DevEvent' ('userId', 'deviceId', 'event_date', 'event', 'value', 'channel', 'usingId') VALUES (1, 1, '2020-05-27 18:00:53', 200, 0.222, 2, 1);
INSERT INTO 'DevEvent' ('userId', 'deviceId', 'event_date', 'event', 'value', 'channel', 'usingId') VALUES (1, 1, '2020-05-27 18:00:54', 200, 1.23, 3, 1);

INSERT INTO 'Admin' ('version', 'military_number', 'complect_number', 'pasword') VALUES ('1.01', '35621', '001404', '1111');
