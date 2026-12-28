CREATE FILE fileOutput.txt;

MARKBOOKS;

CREATE MARKSHEET students({
    "student_id":"str",
    "student_name":"str",
    "student_mark":"int"
});

CREATE MARKSHEET students({
    "id":"str",
    "name":"str"
});

MARKSHEETS;

INSERT INTO students LOC 1
SET ["S001","Alex",85];
INSERT INTO students LOC 2
SET ["S002","John",90];
INSERT INTO students LOC 3
SET ["S003","David",78];

PRINT students;