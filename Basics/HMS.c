#include <stdio.h> 
#include <stdlib.h> 
#include <string.h>

struct Patient { int id, age; char name[50], gender[15], disease[50], phone[15]; };

struct Doctor { int id; char name[50], specialization[50]; };

void addPatient(); 
void displayPatients(); 
void searchPatient(); 
void updatePatient(); 
void deletePatient(); 
void addDoctor(); 
void displayDoctors(); 
void appointment(); 
void billing();

int main() { 
    int choice;

    while (1) {
    printf("\n\n====================================");
    printf("\n       HOSPITAL MANAGEMENT SYSTEM");
    printf("\n====================================");
    printf("\n1. Add Patient");
    printf("\n2. Display Patients");
    printf("\n3. Search Patient");
    printf("\n4. Update Patient");
    printf("\n5. Delete Patient");
    printf("\n6. Add Doctor");
    printf("\n7. Display Doctors");
    printf("\n8. Book Appointment");
    printf("\n9. Generate Bill");
    printf("\n10. Exit");
    printf("\n====================================");
    printf("\nEnter Your Choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("\nInvalid input!");
        return 0;
    }

    switch (choice) {
        case 1: addPatient(); break;
        case 2: displayPatients(); break;
        case 3: searchPatient(); break;
        case 4: updatePatient(); break;
        case 5: deletePatient(); break;
        case 6: addDoctor(); break;
        case 7: displayDoctors(); break;
        case 8: appointment(); break;
        case 9: billing(); break;
        case 10:
            printf("\nThank You!");
            exit(0);
        default:
            printf("\nInvalid Choice!");
    }
}

return 0;


}

void addPatient() { FILE *fp; struct Patient p, temp;

fp = fopen("patients.dat", "ab+");

if (fp == NULL) {
    printf("\nFile Error!");
    return;
}

printf("\nEnter Patient ID: ");
scanf("%d", &p.id);

rewind(fp);

while (fread(&temp, sizeof(temp), 1, fp)) {
    if (temp.id == p.id) {
        printf("\nPatient ID Already Exists!");
        fclose(fp);
        return;
    }
}

printf("Enter Name: ");
scanf(" %49[^\n]", p.name);

printf("Enter Age: ");
scanf("%d", &p.age);

printf("Enter Gender: ");
scanf(" %14s", p.gender);

printf("Enter Disease: ");
scanf(" %49[^\n]", p.disease);

printf("Enter Phone: ");
scanf(" %14s", p.phone);

fwrite(&p, sizeof(p), 1, fp);
fclose(fp);

printf("\nPatient Added Successfully!");


}

void displayPatients() { FILE *fp; struct Patient p; int count = 0;

fp = fopen("patients.dat", "rb");

if (fp == NULL) {
    printf("\nNo Patient Records Found!");
    return;
}

printf("\n========== PATIENT RECORDS ==========");

while (fread(&p, sizeof(p), 1, fp)) {
    printf("\n\nPatient ID: %d", p.id);
    printf("\nName: %s", p.name);
    printf("\nAge: %d", p.age);
    printf("\nGender: %s", p.gender);
    printf("\nDisease: %s", p.disease);
    printf("\nPhone: %s", p.phone);
    count++;
}

if (count == 0)
    printf("\nNo Records Available!");

fclose(fp);


}

void searchPatient() { FILE *fp; struct Patient p; int id, found = 0;

fp = fopen("patients.dat", "rb");

if (fp == NULL) {
    printf("\nNo Records Found!");
    return;
}

printf("\nEnter Patient ID: ");
scanf("%d", &id);

while (fread(&p, sizeof(p), 1, fp)) {
    if (p.id == id) {
        printf("\nPatient Found!");
        printf("\nName: %s", p.name);
        printf("\nAge: %d", p.age);
        printf("\nGender: %s", p.gender);
        printf("\nDisease: %s", p.disease);
        printf("\nPhone: %s", p.phone);
        found = 1;
        break;
    }
}

if (!found)
    printf("\nPatient Not Found!");

fclose(fp);


}

void updatePatient() { FILE *fp, *temp; struct Patient p; int id, found = 0;

fp = fopen("patients.dat", "rb");
if (fp == NULL) {
    printf("\nNo Records Found!");
    return;
}

temp = fopen("temp.dat", "wb");
if (temp == NULL) {
    fclose(fp);
    printf("\nFile Error!");
    return;
}

printf("\nEnter Patient ID to Update: ");
scanf("%d", &id);

while (fread(&p, sizeof(p), 1, fp)) {
    if (p.id == id) {
        printf("\nEnter New Name: ");
        scanf(" %49[^\n]", p.name);

        printf("Enter New Age: ");
        scanf("%d", &p.age);

        printf("Enter New Gender: ");
        scanf(" %14s", p.gender);

        printf("Enter New Disease: ");
        scanf(" %49[^\n]", p.disease);

        printf("Enter New Phone: ");
        scanf(" %14s", p.phone);

        found = 1;
    }

    fwrite(&p, sizeof(p), 1, temp);
}

fclose(fp);
fclose(temp);

if (remove("patients.dat") != 0 ||
    rename("temp.dat", "patients.dat") != 0) {
    printf("\nFile Update Error!");
    return;
}

if (found)
    printf("\nPatient Updated Successfully!");
else
    printf("\nPatient Not Found!");


}

void deletePatient() { FILE *fp, *temp; struct Patient p; int id, found = 0;

fp = fopen("patients.dat", "rb");

if (fp == NULL) {
    printf("\nNo Records Found!");
    return;
}

temp = fopen("temp.dat", "wb");

if (temp == NULL) {
    fclose(fp);
    printf("\nFile Error!");
    return;
}

printf("\nEnter Patient ID to Delete: ");
scanf("%d", &id);

while (fread(&p, sizeof(p), 1, fp)) {
    if (p.id == id) {
        found = 1;
    } else {
        fwrite(&p, sizeof(p), 1, temp);
    }
}

fclose(fp);
fclose(temp);

if (remove("patients.dat") != 0 ||
    rename("temp.dat", "patients.dat") != 0) {
    printf("\nFile Update Error!");
    return;
}

if (found)
    printf("\nPatient Deleted Successfully!");
else
    printf("\nPatient Not Found!");


}

void addDoctor() { FILE *fp; struct Doctor d;

fp = fopen("doctors.dat", "ab");

if (fp == NULL) {
    printf("\nFile Error!");
    return;
}

printf("\nEnter Doctor ID: ");
scanf("%d", &d.id);

printf("Enter Doctor Name: ");
scanf(" %49[^\n]", d.name);

printf("Enter Specialization: ");
scanf(" %49[^\n]", d.specialization);

fwrite(&d, sizeof(d), 1, fp);
fclose(fp);

printf("\nDoctor Added Successfully!");


}

void displayDoctors() { FILE *fp; struct Doctor d; int count = 0;

fp = fopen("doctors.dat", "rb");

if (fp == NULL) {
    printf("\nNo Doctor Records Found!");
    return;
}

printf("\n========== DOCTOR DETAILS ==========");

while (fread(&d, sizeof(d), 1, fp)) {
    printf("\n\nDoctor ID: %d", d.id);
    printf("\nDoctor Name: %s", d.name);
    printf("\nSpecialization: %s", d.specialization);
    count++;
}

if (count == 0)
    printf("\nNo Doctors Available!");

fclose(fp);


}

void appointment() { FILE *fp; struct Patient p; struct Doctor d; int pid, did, pfound = 0, dfound = 0;

printf("\nEnter Patient ID: ");
scanf("%d", &pid);

printf("Enter Doctor ID: ");
scanf("%d", &did);

fp = fopen("patients.dat", "rb");

if (fp != NULL) {
    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id == pid) {
            pfound = 1;
            break;
        }
    }
    fclose(fp);
}

fp = fopen("doctors.dat", "rb");

if (fp != NULL) {
    while (fread(&d, sizeof(d), 1, fp)) {
        if (d.id == did) {
            dfound = 1;
            break;
        }
    }
    fclose(fp);
}

if (pfound && dfound) {
    printf("\nAppointment Booked Successfully!");
    printf("\nPatient Name: %s", p.name);
    printf("\nDoctor Name: %s", d.name);
} else {
    printf("\nPatient or Doctor Not Found!");
}


}

void billing() { FILE *fp; struct Patient p; int id, found = 0; float consultation, medicine, room, total;

fp = fopen("patients.dat", "rb");

if (fp == NULL) {
    printf("\nNo Patient Records!");
    return;
}

printf("\nEnter Patient ID: ");
scanf("%d", &id);

while (fread(&p, sizeof(p), 1, fp)) {
    if (p.id == id) {
        found = 1;
        break;
    }
}

fclose(fp);

if (!found) {
    printf("\nPatient Not Found!");
    return;
}

printf("\nConsultation Charges: ");
scanf("%f", &consultation);

printf("Medicine Charges: ");
scanf("%f", &medicine);

printf("Room Charges: ");
scanf("%f", &room);

total = consultation + medicine + room;

printf("\n========== HOSPITAL BILL ==========");
printf("\nPatient ID: %d", p.id);
printf("\nPatient Name: %s", p.name);
printf("\nConsultation: Rs. %.2f", consultation);
printf("\nMedicine: Rs. %.2f", medicine);
printf("\nRoom: Rs. %.2f", room);
printf("\n-----------------------------------");
printf("\nTotal Bill: Rs. %.2f", total);
printf("\n===================================");


}