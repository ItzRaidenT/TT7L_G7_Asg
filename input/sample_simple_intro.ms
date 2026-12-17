CREATE FILE fileOutput.txt;

MARKBOOKS;

CREATE MARKSHEET students({
    "student_id":"str",
    "student_name":"str",
    "student_mark":"int"
});

MARKSHEETS;

INSERT INTO students LOC 1
SET ["S001","Alex",85];

PRINT students;