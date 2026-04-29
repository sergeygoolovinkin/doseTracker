WITH dose4device AS
 (SELECT userId, deviceId, MAX(value) as dose, channel
       FROM DevEvent
           WHERE event = 200 AND event_date < datetime('now','localtime')
           GROUP BY userId, deviceId, channel),
 dose4user AS
 (SELECT userId, SUM(dose) as sumdose, channel
       FROM dose4device
           GROUP BY userId, channel),
 dose_list AS
 (SELECT j1.userId as userId, j1.sumdose as doseG, j2.sumdose as doseN FROM dose4user j1 LEFT JOIN dose4user j2 ON (j1.userId = j2.userId AND j1.channel != j2.channel) GROUP BY j1.userId),
 gdose_list AS
 (SELECT Users.groupId as gid, SUM(dose_list.doseG) as doseG, SUM(dose_list.doseN)as doseN FROM Users LEFT JOIN dose_list ON Users.id = dose_list.userId GROUP BY Users.groupId),

 group_user AS
 (Select Groups.id as gid, pid, rid, name, ro, Count(users.groupId) as cnt
        FROM Groups Left Join Users ON users.groupId = groups.id GROUP BY groups.Id
        ORDER BY Groups.pid, Groups.rid)

 SELECT group_user.gid as gid, pid, rid, name, ro, cnt, doseG+doseN as dose FROM group_user LEFT JOIN gdose_list ON group_user.gid = gdose_list.gid ORDER BY pid, rid
