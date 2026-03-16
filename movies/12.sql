SELECT movies.title
FROM movies
JOIN stars
    ON stars.movie_id = movies.id
JOIN people
    ON people.id = stars.person_id
WHERE name = "Bradley Cooper" AND movies.id in
    (SELECT movies.id
    FROM movies
    JOIN stars
        ON stars.movie_id = movies.id
    JOIN people
        ON people.id = stars.person_id
    WHERE name = "Jennifer Lawrence")
;
