--
--  описание личного состава
--
CREATE TABLE 'Users' (
'id' INTEGER NOT NULL  DEFAULT NULL PRIMARY KEY AUTOINCREMENT,
-- данные военнослужащего
'firstname' TEXT NOT NULL ,
'middlename' TEXT DEFAULT NULL,
'surname' TEXT NOT NULL ,
-- подразделение из списка
'department' INTEGER DEFAULT NULL REFERENCES 'Groups' ('id'),
-- дата рождения
'birthday' INTEGER NOT NULL ,
-- личный номер, формат 'AA-0000000'
'personalId' TEXT NOT NULL  DEFAULT 'А-0000000',
-- звание из списка
'rank' INTEGER DEFAULT NULL REFERENCES 'RankType' ('id'),
-- должность
'post' TEXT DEFAULT NULL,
-- параметры категории облучения
-- член летного экипажа
'flightCrew' INTEGER DEFAULT 0,
-- категория А, Б
'class' INTEGER DEFAULT 0,
-- комментарий
'comment' TEXT DEFAULT NULL,
-- тип прибора прикрепленный к военнослужащему из списка
'deviceId' INTEGER DEFAULT NULL REFERENCES 'DeviceType' ('id'),
-- серийный номер устройства
'deviceSerial' INTEGER DEFAULT NULL,
-- дата когда прибор выдан военнослужащему
'assignDate' INTEGER DEFAULT NULL
);

--
--  структура подразделений, древовидная структура
--
CREATE TABLE 'Groups' (
'id' INTEGER NOT NULL  PRIMARY KEY AUTOINCREMENT,
'pid' INTEGER DEFAULT NULL,
'name' TEXT NOT NULL ,
'description' TEXT DEFAULT NULL,
);

-- военнослужащие по подразделениям
CREATE TABLE 'Users2Groups' (
'userId' INTEGER NOT NULL  REFERENCES 'Users' ('id'),
'groupId' INTEGER NOT NULL  REFERENCES 'Groups' ('id'),
PRIMARY KEY (userId, groupId)
);

-- список возможных приборов
CREATE TABLE 'DeviceType' (
'id' INTEGER NOT NULL  PRIMARY KEY AUTOINCREMENT,
'name' TEXT NOT NULL ,
'connector' TEXT NOT NULL
);

-- список возможных званий
-- 'name' - наименование
-- 'rankLevel'  0 - рядовой, 1 - офицер
CREATE TABLE 'RankType' (
'id' INTEGER NOT NULL  PRIMARY KEY AUTOINCREMENT,
'name' TEXT NOT NULL ,
'rankLevel' INTEGER NOT NULL REFERENCES 'RankLevel' ('id')
);

-- список уровня званий
-- 'name' - наименование типа воинского звания
CREATE TABLE 'RankLevel' (
'id' INTEGER NOT NULL  PRIMARY KEY AUTOINCREMENT,
'name' TEXT NOT NULL
);

CREATE TABLE 'Options' (
'settings' INTEGER NOT NULL ,
'interval' INTEGER NOT NULL  DEFAULT 7,
'edColors' NONE NOT NULL  DEFAULT 0,
'medColors' NONE NOT NULL
);

CREATE TABLE 'Thresholds' (
'id' INTEGER NOT NULL  PRIMARY KEY AUTOINCREMENT,
'name' TEXT NOT NULL ,
'channel' INTEGER NOT NULL ,
'period' INTEGER NOT NULL  DEFAULT 7,
'value' REAL NOT NULL  DEFAULT 0.0001,
'isUser' INTEGER NOT NULL  DEFAULT 1
);

CREATE TABLE 'GroupThresholds' (
'groupId' INTEGER NOT NULL  REFERENCES 'Groups' ('id'),
'thresholdId' INTEGER NOT NULL  REFERENCES 'Threshold' ('id'),
PRIMARY KEY (groupId, thresholdId)
);

CREATE TABLE 'Events' (
'id' INTEGER NOT NULL  PRIMARY KEY AUTOINCREMENT,
'dateTime' INTEGER NOT NULL ,
'userId' INTEGER DEFAULT NULL REFERENCES 'Users' ('id'),
'deviceId' INTEGER NOT NULL  REFERENCES 'DeviceType' ('id'),
'deviceSerial' INTEGER NOT NULL ,
'eventType' INTEGER NOT NULL ,
'value' REAL DEFAULT NULL,
'channel' INTEGER DEFAULT NULL,
'comment' TEXT DEFAULT NULL
);

--
--  административные параметры
--  military unit number(mun)[номер восковой части] (формат: целое 7 знаков)
--  kit number(kn)[номер комплекта]                 (формат: целое 4 знака)
--  password(pass)[пароль]                          (формат: целое 4 знака)
CREATE TABLE 'Service' (
'version' INTEGER NOT NULL  DEFAULT 1
'mun' INTEGER NOT NULL  DEFAULT 0
'kn' INTEGER NOT NULL  DEFAULT 0
'pass' INTEGER NOT NULL  DEFAULT 0
);

-- регистрация административных параметров
-- заполнение: номер воинской части, номер комплекта, пароль
INSERT INTO 'Service' ('version', 'mun', 'kn', 'pass') VALUES (1, 0, 0, 0);

INSERT INTO 'Options' ('settings', 'interval', 'edColors', 'medColors') VALUES (1, 7, X'01ffff88887575fafa000001ffff7373ffff8989000001fffffefe81811e1e0000', X'01ffff40400000f9f9000001ffff0000bfbf3030000001ffffc0c0404000000000');

-- заполнение структуры подразделения по умолчанию
INSERT INTO 'Groups' ('name', 'description')        VALUES ('Батальон', '');
INSERT INTO 'Groups' ('name', 'description', 'pid') VALUES ('Рота', '', 1);
INSERT INTO 'Groups' ('name', 'description', 'pid') VALUES ('Взвод 1', '', 2);
INSERT INTO 'Groups' ('name', 'description', 'pid') VALUES ('Взвод 2', '', 2);
INSERT INTO 'Groups' ('name', 'description', 'pid') VALUES ('Взвод 3', '', 2);
INSERT INTO 'Groups' ('name', 'description', 'pid') VALUES ('Отделение 1', '', 3);
INSERT INTO 'Groups' ('name', 'description', 'pid') VALUES ('Отделение 2', '', 3);
INSERT INTO 'Groups' ('name', 'description', 'pid') VALUES ('Отделение 3', '', 3);
INSERT INTO 'Groups' ('name', 'description', 'pid') VALUES ('Отделение 1', '', 4);
INSERT INTO 'Groups' ('name', 'description', 'pid') VALUES ('Отделение 2', '', 4);
INSERT INTO 'Groups' ('name', 'description', 'pid') VALUES ('Отделение 3', '', 4);
INSERT INTO 'Groups' ('name', 'description', 'pid') VALUES ('Отделение 1', '', 5);
INSERT INTO 'Groups' ('name', 'description', 'pid') VALUES ('Отделение 2', '', 5);
INSERT INTO 'Groups' ('name', 'description', 'pid') VALUES ('Отделение 3', '', 5);
INSERT INTO 'Groups' ('name', 'description', 'pid') VALUES ('Вне подразделений', '');

-- заполнение списка состав воинских званий
INSERT INTO 'RankType' ('name') VALUES ('Рядовой');
INSERT INTO 'RankType' ('name') VALUES ('Сержант');
INSERT INTO 'RankType' ('name') VALUES ('Прапорщик');
INSERT INTO 'RankType' ('name') VALUES ('Младший офицер');
INSERT INTO 'RankType' ('name') VALUES ('Старший офицер');
INSERT INTO 'RankType' ('name') VALUES ('Высший офицер');

-- заполнение списка воинских званий
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Рядовой', 1);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Ефрейтор', 1);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Младший сержант', 2);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Сержант', 2);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Старший сержант', 2);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Старшина', 2);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Прапорщик', 3);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Старший прапорщик', 3);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Младший лейтенант', 4);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Лейтенант', 4);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Старший лейтенант', 4);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Капитан', 4);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Майор', 5);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Подполковник', 5);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Полковник', 5);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Генерал-майор', 6);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Генерал-лейтенант', 6);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Генерал-полковник', 6);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Генерал армии', 6);
INSERT INTO 'RankType' ('name', 'rankLevel') VALUES ('Маршал /Российской Федерации', 6);


INSERT INTO 'Users' ('firstname', 'surname', 'birthday', 'access', 'login', 'password', 'comment') VALUES ('Администратор', 'Administrator', '1982-06-26', 131, 'admin', 'admin', 'Главный администратор программы');
INSERT INTO 'Users2Groups' ('userId', 'groupId') VALUES (1, 1);

-- заполнение списка типов приборов
INSERT INTO 'DeviceType' ('name', 'connector') VALUES ('Дозиметр',  'd16_1');
INSERT INTO 'DeviceType' ('name', 'connector') VALUES ('Слепыш',    'd16_2');
