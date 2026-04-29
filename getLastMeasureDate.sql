SELECT MAX(event_date) as maxdate FROM DevEvent WHERE (event = 100 OR event = 200) 
 GROUP BY userId, deviceId, usingId HAVING  (userId = %1 AND deviceId = %2 AND usingId = %3)
