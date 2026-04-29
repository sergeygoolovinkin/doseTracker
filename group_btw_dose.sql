WITH list_dose_from AS
  (SELECT userId, deviceId, usingId, MAX(value) as mvalue, channel FROM DevEvent
  WHERE event = 200 AND event_date < datetime('%1') GROUP BY userId, deviceId, usingId, channel),

 list_dose_to AS
  (SELECT userId, deviceId, usingId, MAX(value) as mvalue, channel FROM DevEvent
  WHERE event = 200 AND event_date < datetime('%2') GROUP BY userId, deviceId, usingId, channel),

 sum_dose_from AS
 (SELECT userId, SUM(mvalue) as sumdose, channel FROM list_dose_from GROUP BY userId, channel),

 sum_dose_to AS
 (SELECT userId, SUM(mvalue) as sumdose, channel FROM list_dose_to GROUP BY userId, channel),

dose AS
 (SELECT  sum_dose_to.userId,
        CASE WHEN sum_dose_to.sumdose IS NULL AND sum_dose_from.sumdose IS NULL THEN 0
                 WHEN sum_dose_from.sumdose IS NULL AND NOT sum_dose_to.sumdose IS NULL THEN sum_dose_to.sumdose
                 WHEN NOT sum_dose_from.sumdose IS NULL AND NOT sum_dose_to.sumdose IS NULL THEN (sum_dose_to.sumdose - sum_dose_from.sumdose)
        END	 as rdose,
        sum_dose_to.channel
        FROM sum_dose_to LEFT JOIN sum_dose_from ON sum_dose_to.userId = sum_dose_from.userId AND sum_dose_to.channel = sum_dose_from.channel),

 row_dose AS
 (SELECT j1.userId as userId, j1.rdose as doseG, j2.rdose as doseN FROM dose j1
    LEFT JOIN dose j2 ON (j1.userId = j2.userId AND j1.channel != j2.channel) GROUP BY j1.userId)

 SELECT surname, firstname, middlename, personalN, Rank.name, row_dose.doseG, row_dose.doseN, groupId
    FROM Users LEFT JOIN row_dose ON Users.id = row_dose.userId INNER JOIN Rank ON Rank.Id = Users.RankId
    WHERE Users.groupId = %3
