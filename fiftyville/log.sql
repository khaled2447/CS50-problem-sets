-- Keep a log of any SQL queries you execute as you solve the mystery.

-- July 28, 2023 and that it took place on Humphrey Street
-- checking crimes that match information for description

SELECT description
FROM crime_scene_reports
WHERE year = 2023 AND month = 7 AND day = 28 AND street = "Humphrey Street";

-- exact time of crime 10:15 am and crime scene is the bakery, all three witnesses also mention the bakery

--similar querey to check transcript

SELECT transcript
FROM interviews
WHERE year = 2023 AND month = 7 AND day = 28;

-- according to testimonies that mention the bakeries 1. within 10 minutes of the theft the theif left by car so 10:25 am
-- 2. theif was withrawing money earlier that day at the atm on "Leggett Street"
-- 3. accompilace was called by the theif so he would buy plane tickets on july 29th, phone call lasted less than on minute
-- and took place between 10:15 AM and 10:25 AM

--getting information from security logs in specified time range

SELECT activity, license_plate, minute
FROM bakery_security_logs
WHERE year = 2023 AND month = 7 AND day = 28 AND hour = 10 AND minute > 15 and minute < 35;

--"322W7JE" and "0NTHK55" (2m diff) are most likely but "L93JTIZ" (4m diff) is also feasible

--checking license plates in people table

SELECT *
FROM people
WHERE license_plate IN ("322W7JE", "0NTHK55", "L93JTIZ", "5P2BI95", "94KL13X" ,"6P58WS2", "4328GD8", "G412CB7");

-- got three phone numbers will check them against phone logs acoording to third witness testimony
-- ("(829) 555-5269", "(770) 555-1861", "(499) 555-9472")

SELECT receiver, duration, caller, name
FROM phone_calls
join people
on people.phone_number = caller
WHERE year = 2023 AND month = 7 AND day = 28 AND duration > 40 AND duration < 80
AND caller in ("(829) 555-5269", "(770) 555-1861", "(499) 555-9472", "(367) 555-5533", "(389) 555-5198", "(130) 555-0289", "(301) 555-4174", "(725) 555-4692" );

--diana and kelsey are now suspects iman is innocent

--checking for atm transactions at Legget street made by diana and kelsey

SELECT NAME, transaction_type
FROM people
JOIN bank_accounts
    ON bank_accounts.person_id = people.id
JOIN atm_transactions
    ON atm_transactions.account_number = bank_accounts.account_number
WHERE year = 2023 AND month = 7 AND day = 28 AND atm_location = "Leggett Street";

-- Diana is now the main suspect

--getting name of accompilace

SELECT *
FROM people
WHERE phone_number =
(
    SELECT receiver
    FROM phone_calls
    WHERE year = 2023 AND month = 7 AND day = 28 AND duration > 40 AND duration < 80
    AND caller = "(770) 555-1861"
);

--likely that the accompilace is Philips

--Getting airport name
SELECT *
FROM airports
WHERE city = "Fiftyville";
--"Fiftyville Regional Airport" id = 8

--getting city that they escaped to

select *
from airports
where id =
(
    SELECT destination_airport_id
    FROM flights
    WHERE year = 2023 AND month = 7 AND day = 29 AND origin_airport_id = 8
    order by hour asc, minute asc
    limit 1
)
;

--city they escaped to likely New York City

--checking flight list

SELECT people.passport_number, name
FROM passengers
JOIN people
    ON people.passport_number = passengers.passport_number
WHERE flight_id =
(
    SELECT id
    FROM flights
    WHERE year = 2023 AND month = 7 AND day = 29 AND origin_airport_id = 8
    order by hour asc, minute asc
    limit 1
);

--diana isn't on flight but kelsey is

SELECT *
FROM people
WHERE phone_number =
(
    SELECT receiver
    FROM phone_calls
    WHERE year = 2023 AND month = 7 AND day = 28 AND duration > 40 AND duration < 80
    AND caller =
    (
        SELECT phone_number
        FROM people
        WHERE name = "Kelsey"
    )
);

--accompilace may be Melissa if Kelsey is guilty

--Checking atm transactions again
SELECT NAME, transaction_type
FROM people
JOIN bank_accounts
    ON bank_accounts.person_id = people.id
JOIN atm_transactions
    ON atm_transactions.account_number = bank_accounts.account_number
WHERE year = 2023 AND month = 7 AND day = 28 AND atm_location = "Leggett Street";

--kelsey did not withdraw money that day

--checking all flights manually
-- 36 43 23 53 18


SELECT people.passport_number, name
FROM passengers
JOIN people
    ON people.passport_number = passengers.passport_number
WHERE flight_id = 36;

--diana on flight 18 which is the latest flight
--melissa on flight 53

--checking city diana went
select *
from airports
where id =
(
    SELECT destination_airport_id
    FROM flights
    WHERE year = 2023 AND month = 7 AND day = 29 AND origin_airport_id = 8
    order by hour desc, minute desc
    limit 1
)
;

--boston

--i took the closest two times at first to the 10 minute mark when the car left and that was a wrong assumption i included
--more plates and its likely bruce
