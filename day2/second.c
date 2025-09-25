#include <stdio.h>
#include <string.h>

struct dob {
    int day;
    int month;
    int year;
};

struct student_info {
    int roll_no;
    char name[50];
    float CGPA;
    struct dob age;
}typedef student;

void dbval(student s) {
    printf("\nCall by Value\n");
    printf("Roll No: %d\n", s.roll_no);
    printf("Name: %s\n", s.name);
    printf("CGPA: %.2f\n", s.CGPA);
    printf("DOB: %02d-%02d-%04d\n", s.age.day, s.age.month, s.age.year);
}

void dba(student *s) {
    printf("\nCall by Address\n");
    printf("Roll No: %d\n", s->roll_no);
    printf("Name: %s\n", s->name);
    printf("CGPA: %.2f\n", s->CGPA);
    printf("DOB: %02d-%02d-%04d\n", s->age.day, s->age.month, s->age.year);
}

int main() {
    student st;

    st.roll_no = 101;
    strcpy(st.name, "Rahul Sharma");
    st.CGPA = 8.76;
    st.age.day = 15;
    st.age.month = 8;
    st.age.year = 2003;

    dbval(st);
    dba(&st);

    return 0;
}
