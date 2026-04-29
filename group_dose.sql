WITH list_dose AS
 (SELECT userId, deviceId, usingId, MAX(value) as mvalue, channel
 FROM DevEvent
 WHERE event = 200 AND event_date < datetime('now','localtime')
 GROUP BY userId, deviceId, usingId, channel),

sum_dose AS
 (SELECT userId, SUM(mvalue) as sumdose, channel
 FROM list_dose GROUP BY userId, channel),

row_dose AS
 (SELECT j1.userId as userId, j1.sumdose as doseG, j2.sumdose as doseN FROM sum_dose j1
        LEFT JOIN sum_dose j2 ON (j1.userId = j2.userId AND j1.channel != j2.channel) GROUP BY j1.userId)

SELECT surname, firstname, middlename, personalN, Rank.name, row_dose.doseG, row_dose.doseN, groupId
        FROM Users LEFT JOIN row_dose ON Users.id = row_dose.userId INNER JOIN Rank ON Rank.Id = Users.RankId
  WHERE Users.groupId = %1
