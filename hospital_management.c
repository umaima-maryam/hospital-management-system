#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>   // strcasecmp

#define HOSPITAL_FILE "hospitals.txt"
#define PATIENT_FILE  "patients.txt"
#define DOCTOR_FILE  "doctors.txt"


//ADMIN MODE
void display_admin();
//sub functions
void add_hospital();
void display_hospitals(); 
void display_hospital_by_city(); 
void sort_hospital_by_price(); 
void sort_hospital_by_bed();
void sort_hospital_by_name();
void sort_hospital_by_review();
//DOCTOR MODE
void display_doctor();
//sub functions
void view_doctor_profile(); 
void search_patient_by_ID();
void add_prescription();
void update_treatment_status();
void view_patient_details();
void add_doctor_data();
//PATIENT MODE
void display_patient();
//sub functions
void register_patient();
void view_profile();
void view_prescription();
//saftey function
int hospitalExists(int id); // Check if a hospital ID already exists
//input helpers
int read_int(void);
void read_text(char *out, int size);




/*========HOSPITAL STRUCTRE=======*/

struct Hospital {
    char city[30];
    char name[50];
    int id;
    int available_beds;
    float bed_price;
    float rating;
    int reviews;
};
/*========PATIENT STRUCTURE=======*/
struct Patient 
{
    char name[50];
    int id;
    int age;
    char status[20];
    char prescription[100];
    char disease[50];
    int hospital_id;
};

/*======== DOCTOR STRUCTURE=======*/
struct Doctor {
    int id;
    char name[30];
    char specialization[30];
};

/*======================= INPUT HELPERS =======================*/
// Reads a whole line and returns it as a number (re-asks on wrong input)
int read_int(void)
{
    char line[64];
    int value, ch;
    while (1)
    {
        if (!fgets(line, sizeof(line), stdin)) exit(0);
        if (!strchr(line, '\n')) while ((ch = getchar()) != '\n' && ch != EOF);
        if (sscanf(line, "%d", &value) == 1) return value;
        printf("Invalid input. Enter a number: ");
    }
}

// Reads non-empty text; '|' is not allowed because it separates fields in the file
void read_text(char *out, int size)
{
    int ch;
    while (1)
    {
        if (!fgets(out, size, stdin)) exit(0);
        if (!strchr(out, '\n')) while ((ch = getchar()) != '\n' && ch != EOF);
        out[strcspn(out, "\n")] = '\0';
        if (out[0] != '\0' && !strchr(out, '|')) return;
        printf("Cannot be empty or contain '|'. Try again: ");
    }
}

int main() {
    int choice;
    do {
        printf("=================================\n");
        printf("=== HOSPITAL MANAGEMENT SYSTEM ===\n");
        printf("=================================\n");
        printf("1. ADMIN\n");
        printf("2. DOCTOR\n");
        printf("3. PATIENT\n");
        printf("0. EXIT\n");
        printf("ENTER YOUR MODE = ");
        choice = read_int();
        switch(choice) {
            case 1: display_admin(); break;// Go to Admin Menu
            case 2: display_doctor(); break;// Go to Doctor Menu
            case 3: display_patient(); break;// Go to Patient Menu
            case 0: printf("Exiting program...\n"); break;
            default: printf("Invalid choice\n");
        }
    } while(choice != 0);
    return 0;
}
/*======================= ADMIN MENU =======================*/
void display_admin()
 {
    int choice;
    do {
        printf("\n==== WELCOME TO ADMIN ===\n");
        printf("1. Add Hospital\n");
        printf("2. Display Hospitals\n");
        printf("3. Display Hospitals by City\n");
        printf("4. Sort Hospitals by Bed Price\n");
        printf("5. Sort Hospitals by Available Beds\n");
        printf("6. Sort Hospitals by Name\n");
        printf("7. Sort Hospitals by Rating & Reviews\n");
        printf("0. EXIT\n");
        printf("ENTER YOUR CHOICE = ");
        choice = read_int();
        switch(choice) {
            case 1: add_hospital(); break;
            case 2: display_hospitals(); break;
            case 3: display_hospital_by_city(); break;
            case 4: sort_hospital_by_price(); break;
            case 5: sort_hospital_by_bed(); break;
            case 6: sort_hospital_by_name(); break;
            case 7: sort_hospital_by_review(); break;
            case 0: printf("Returning to main menu...\n"); break;
            default: printf("Invalid choice\n");// Safety
        }
    } while(choice != 0);
}

/*======================= Doctor MENU =======================*/
void display_doctor() {
    int choice;
    do {
        printf("\n=== DOCTOR MENU ===\n");
        printf("1. View Profile\n");
        printf("2. Search Patient by ID\n");
        printf("3. Add Prescription\n");
        printf("4. Update Patient Status\n");
        printf("5. View Patient details\n");
        printf("6. Add doctor data\n");
        printf("0. Logout\n");
        printf("Enter choice: ");
        choice = read_int();

        switch(choice) {
            case 1: view_doctor_profile(); break;
            case 2: search_patient_by_ID(); break;
            case 3: add_prescription(); break;
            case 4: update_treatment_status(); break;
            case 5: view_patient_details(); break;
            case 6: add_doctor_data();break;
            case 0: printf("LOGGING OUT...\nTHANK YOU....\n"); break;
            default: printf("Invalid choice\n");
        }
    } while(choice != 0);
}
/*======================= Patient MENU =======================*/

void display_patient() 
{
    int choice;
    do {
        printf("\n=== PATIENT MENU ===\n");
        printf("1. Register Patient\n");
        printf("2. View Profile\n");
        printf("3. View Prescription\n");
        printf("0. EXIT\n");
        printf("Enter choice: ");
        choice = read_int();

        switch(choice) 
        {
            case 1: register_patient(); break;
            case 2: view_profile(); break;
            case 3: view_prescription(); break;
            case 0: printf("STAY HEALTHY...\nTHANK YOU FOR VISITING US...\n"); break;
            default: printf("Invalid choice\n");
        }
    } while(choice != 0);
}

/*======================= FUNCTION: CHECK IF HOSPITAL EXISTS =======================*/

int hospitalExists(int id) 
{
    FILE *file = fopen(HOSPITAL_FILE, "rb"); // Open hospital file in binary mode
    // No file means hospital does not exist
    if(file == NULL) return 0;
    struct Hospital h;
    while(fread(&h, sizeof(struct Hospital), 1, file))
        if(h.id == id) { fclose(file); return 1; }
    fclose(file);
    return 0;
}

void add_hospital() 
{
    struct Hospital h;
    int valid, ch;

    printf("\n=== ADD NEW HOSPITAL ===\n");

    // ID check
    do {
        printf("Enter Hospital ID (unique): ");
        h.id = read_int();
        valid = !hospitalExists(h.id);
        if(!valid) printf("Hospital ID already exists! Try another.\n");
    } while(!valid);

    printf("Enter Hospital Name: ");
    read_text(h.name, sizeof(h.name));

    printf("Enter City: ");
    read_text(h.city, sizeof(h.city));

    printf("Enter Available Beds: ");//check for bed input
    while(scanf("%d",&h.available_beds)!=1 || h.available_beds<0) 
    {
        printf("Invalid input. Enter a positive number: ");
        while((ch=getchar())!='\n' && ch!=EOF);
    }
    while((ch=getchar())!='\n' && ch!=EOF);

    printf("Enter Bed Price per Day: ");
    while(scanf("%f",&h.bed_price)!=1 || h.bed_price<0) 
    {
        printf("Invalid input. Enter a positive number: ");
        while((ch=getchar())!='\n' && ch!=EOF);
        /*Keeps calling getchar()
        Throws away every character
        Stops only when:
        a newline \n is found, or
        end-of-file EOF is reached*/
    }
    while((ch=getchar())!='\n' && ch!=EOF);

    printf("Enter Rating (0-5): ");
    while(scanf("%f",&h.rating)!=1 || h.rating<0 || h.rating>5) //validity check for input
    {
        printf("Invalid rating. Enter 0-5: ");
        while((ch=getchar())!='\n' && ch!=EOF);
    }
    while((ch=getchar())!='\n' && ch!=EOF);

    printf("Enter Number of Reviews: ");
    while(scanf("%d",&h.reviews)!=1 || h.reviews<0)
     {
        printf("Invalid input. Enter a positive number: ");
        while((ch=getchar())!='\n' && ch!=EOF);
    }
    while((ch=getchar())!='\n' && ch!=EOF);

    FILE *file = fopen(HOSPITAL_FILE,"ab");
    if(file==NULL)
     { printf("Error saving hospital.\n"); return; }
    fwrite(&h,sizeof(struct Hospital),1,file);
    fclose(file);
    printf("Hospital added successfully!\n");
}


//to display hospitals data
void display_hospitals() 
{
    FILE *file = fopen(HOSPITAL_FILE, "rb");
    if (file == NULL)
     {
        printf("No hospital records found!\n");
        return;
    }
    
    printf("\n=== ALL HOSPITALS ===\n\n");

printf("%-5s %-20s %-15s %-10s %-10s %-10s %-10s\n",
       "ID", "Name", "City", "Beds", "Price", "Rating", "Reviews");

printf("----------------------------------------------------------------------------------\n");

struct Hospital h;
int count = 0;

while (fread(&h, sizeof(struct Hospital), 1, file))
{     //formated output
    printf("%-5d %-20s %-15s %-10d %-10.2f %-10.1f %-10d\n",
           h.id,
           h.name,
           h.city,
           h.available_beds,
           h.bed_price,
           h.rating,
           h.reviews);

    count++;
}
    fclose(file);
    if (count == 0)
    {
        printf("No hospitals found!\n");
    }
     else 
    {
        printf("Total hospitals: %d\n", count);
    }
}


//to find hospitals of a specific city
void display_hospital_by_city()
{
    char city[30];

    printf("Enter city name: ");
    read_text(city, sizeof(city));

    FILE *file = fopen(HOSPITAL_FILE, "rb");
    if (file == NULL)
    {
        printf("No hospital records found!\n");
        return;
    }

    struct Hospital hospitals[100];
    struct Hospital h;
    int count = 0;

    
    while (fread(&h, sizeof(struct Hospital), 1, file) == 1 && count < 100)
    {   // Read hospitals and filter by city (case-insensitive)
        if (strcasecmp(h.city, city) == 0)
        {
            hospitals[count++] = h;
        }
    }
    fclose(file);

    if (count == 0)
    {
        printf("No hospitals found in %s\n", city);
        return;
    }

    // Sort  names of hospitals of specific city alphabetically
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (strcasecmp(hospitals[i].name, hospitals[j].name) > 0)
            {
                struct Hospital temp = hospitals[i];
                hospitals[i] = hospitals[j];
                hospitals[j] = temp;
            }
        }
    }

    // Print header
    printf("\n%-5s %-20s %-15s %-10s %-10s %-10s %-10s\n",
           "ID", "Name", "City", "Beds", "Price", "Rating", "Reviews");
    printf("-------------------------------------------------------------------------------\n");

    // Print hospitals
    for (int i = 0; i < count; i++)
    {
        printf("%-5d %-20s %-15s %-10d %-10.2f %-10.1f %-10d\n",
               hospitals[i].id,
               hospitals[i].name,
               hospitals[i].city,
               hospitals[i].available_beds,
               hospitals[i].bed_price,
               hospitals[i].rating,
               hospitals[i].reviews);
    }

    printf("\nTotal: %d hospital(s) in %s\n", count, city);
}




//display hospitals by price of beds sort 
void sort_hospital_by_price() 
{
    FILE *file = fopen(HOSPITAL_FILE, "rb"); // binary read
    if (file == NULL) 
    {
        printf("No hospital records found!\n");
        return;
    }
    
    struct Hospital hospitals[100];
    int count = 0;
    
    while (count < 100 && fread(&hospitals[count], sizeof(struct Hospital), 1, file) == 1) 
    {
        count++;
    }
    fclose(file);
    
    if (count == 0) 
    {
        printf("No hospitals to sort!\n");
        return;
    }
    
    // Bubble sort by price (descending)
    for (int i = 0; i < count - 1; i++) 
    {
        for (int j = 0; j < count - i - 1; j++) 
        {
            if (hospitals[j].bed_price < hospitals[j + 1].bed_price) 
            {
                struct Hospital temp = hospitals[j];
                hospitals[j] = hospitals[j + 1];
                hospitals[j + 1] = temp;
            }
        }
    }
    
    // Print header
    printf("\n=== HOSPITALS SORTED BY BED PRICE (HIGH TO LOW) ===\n");
    printf("%-5s %-20s %-15s %-10s %-10s %-10s %-10s\n",
           "ID", "Name", "City", "Price", "Beds", "Rating", "Reviews");
    printf("-------------------------------------------------------------------------------\n");
    
    // Print hospitals
    for (int i = 0; i < count; i++) 
    {
        printf("%-5d %-20s %-15s $%-9.2f %-10d %-10.1f %-10d\n",
               hospitals[i].id,
               hospitals[i].name,
               hospitals[i].city,
               hospitals[i].bed_price,
               hospitals[i].available_beds,
               hospitals[i].rating,
               hospitals[i].reviews);
    }
}


// Sort hospitals by number of available beds (descending)
void sort_hospital_by_bed() 
{
    FILE *file = fopen(HOSPITAL_FILE, "rb");
    if (!file) { printf("No hospital records found!\n"); return; }

    struct Hospital hospitals[100];
    int count = 0;
    while (count < 100 && fread(&hospitals[count], sizeof(struct Hospital), 1, file) == 1) count++;
    fclose(file);

    if (count == 0) { printf("No hospitals to sort!\n"); return; }

    // Bubble sort by available beds (descending)
    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - i - 1; j++)
            if (hospitals[j].available_beds < hospitals[j + 1].available_beds)
            {
                struct Hospital temp = hospitals[j];
                hospitals[j] = hospitals[j + 1];
                hospitals[j + 1] = temp;
            }

    printf("\n=== HOSPITALS SORTED BY AVAILABLE BEDS (HIGH TO LOW) ===\n");
    printf("%-5s %-20s %-15s %-10s %-10s %-10s %-10s\n",
           "ID", "Name", "City", "Beds", "Price", "Rating", "Reviews");
    printf("-------------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++)
    {
        printf("%-5d %-20s %-15s %-10d $%-9.2f %-10.1f %-10d\n",
               hospitals[i].id,
               hospitals[i].name,
               hospitals[i].city,
               hospitals[i].available_beds,
               hospitals[i].bed_price,
               hospitals[i].rating,
               hospitals[i].reviews);
    }
}

// Sort hospitals alphabetically by name (A-Z)
void sort_hospital_by_name() 
{
    FILE *file = fopen(HOSPITAL_FILE, "rb");
    if (!file) { printf("No hospital records found!\n"); return; }

    struct Hospital hospitals[100];
    int count = 0;
    while (count < 100 && fread(&hospitals[count], sizeof(struct Hospital), 1, file) == 1) count++;
    fclose(file);

    if (count == 0) { printf("No hospitals to sort!\n"); return; }

    // Bubble sort by name
    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - i - 1; j++)
            if (strcasecmp(hospitals[j].name, hospitals[j + 1].name) > 0)
            {
                struct Hospital temp = hospitals[j];
                hospitals[j] = hospitals[j + 1];
                hospitals[j + 1] = temp;
            }

    printf("\n=== HOSPITALS SORTED BY NAME (A-Z) ===\n");
    printf("%-5s %-20s %-15s %-10s %-10s %-10s %-10s\n",
           "ID", "Name", "City", "Beds", "Price", "Rating", "Reviews");
    printf("-------------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++)
    {
        printf("%-5d %-20s %-15s %-10d $%-9.2f %-10.1f %-10d\n",
               hospitals[i].id,
               hospitals[i].name,
               hospitals[i].city,
               hospitals[i].available_beds,
               hospitals[i].bed_price,
               hospitals[i].rating,
               hospitals[i].reviews);
    }
}


// Sort hospitals by rating (desc) then reviews (desc)
void sort_hospital_by_review() 
{
    FILE *file = fopen(HOSPITAL_FILE, "rb");
    if (!file) { printf("No hospital records found!\n"); return; }

    struct Hospital hospitals[100];
    int count = 0;
    while (count < 100 && fread(&hospitals[count], sizeof(struct Hospital), 1, file) == 1) count++;
    fclose(file);

    if (count == 0) { printf("No hospitals to sort!\n"); return; }

    // Bubble sort by rating then reviews (both descending)
    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - i - 1; j++)
        {
            int swap = 0;
            if (hospitals[j].rating < hospitals[j + 1].rating)
                swap = 1;
            else if (hospitals[j].rating == hospitals[j + 1].rating &&
                     hospitals[j].reviews < hospitals[j + 1].reviews)
                swap = 1;

            if (swap)
            {
                struct Hospital temp = hospitals[j];
                hospitals[j] = hospitals[j + 1];
                hospitals[j + 1] = temp;
            }
        }

    printf("\n=== HOSPITALS SORTED BY RATING & REVIEWS ===\n");
    printf("%-5s %-20s %-10s %-10s %-15s %-10s %-10s\n",
           "ID", "Name", "Rating", "Reviews", "City", "Beds", "Price");
    printf("-------------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++)
    {
        printf("%-5d %-20s %-10.1f %-10d %-15s %-10d $%-9.2f\n",
               hospitals[i].id,
               hospitals[i].name,
               hospitals[i].rating,
               hospitals[i].reviews,
               hospitals[i].city,
               hospitals[i].available_beds,
               hospitals[i].bed_price);
    }
}

//
void view_doctor_profile() 
{
    int doctor_id;
    printf("Enter your Doctor ID: ");
    doctor_id = read_int();
    
    FILE *file = fopen(DOCTOR_FILE, "rb");
    if (file == NULL) //safety chck for file existance
    {
        printf("Doctor data not found!\n");
        return;
    }
    
    struct Doctor d;
    int found = 0;
    
    while (fread(&d, sizeof(struct Doctor), 1, file)) 
    {
        if (d.id == doctor_id) 
        {
            printf("\n--- DOCTOR PROFILE ---\n");
            printf("ID: %d\n", d.id);
            printf("Name: %s\n", d.name);
            printf("Specialization: %s\n", d.specialization);
            found = 1;
            break;
        }
    }
    
    fclose(file);
    
    if (!found) //safety check for record existance
    {
        printf("Doctor not found!\n");
    }
}


void search_patient_by_ID() 
{
    int patient_id;
    printf("Enter Patient ID to search: ");
    patient_id = read_int();

    FILE *file = fopen(PATIENT_FILE, "r");
    if (file == NULL)
    {
        printf("Patient data not found!\n");
        return;
    }

    struct Patient p;
    int found = 0;

    while (fscanf(file,
        "%d|%49[^|]|%d|%49[^|]|%19[^|]|%99[^|]|%d",
        &p.id, p.name, &p.age,
        p.disease, p.status,
        p.prescription, &p.hospital_id) == 7)
    {
        if (p.id == patient_id)
        {
            printf("\n=== PATIENT DETAILS ===\n");
            printf("ID: %d\n", p.id);
            printf("Name: %s\n", p.name);
            printf("Age: %d\n", p.age);
            printf("Disease: %s\n", p.disease);
            printf("Status: %s\n", p.status);
            printf("Prescription: %s\n", p.prescription);
            printf("Hospital ID: %d\n", p.hospital_id);
            found = 1;
            break;
        }
    }

    fclose(file);

    if (!found)
        printf("Patient with ID %d not found!\n", patient_id);
}
void add_prescription()
{
    int patient_id;
    printf("Enter Patient ID: ");
    patient_id = read_int();

    FILE *file = fopen(PATIENT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");

    if (!file || !temp)
    {
        if (file) fclose(file);
        if (temp) { fclose(temp); remove("temp.txt"); }
        printf("Patient data not found!\n");
        return;
    }

    struct Patient p;
    int found = 0;

    while (fscanf(file,
        "%d|%49[^|]|%d|%49[^|]|%19[^|]|%99[^|]|%d",
        &p.id, p.name, &p.age,
        p.disease, p.status,
        p.prescription, &p.hospital_id) == 7)
    {
        if (p.id == patient_id)
        {
            printf("Enter new prescription: ");
            read_text(p.prescription, sizeof(p.prescription));
            found = 1;
        }

        fprintf(temp, "%d|%s|%d|%s|%s|%s|%d\n",
                p.id, p.name, p.age,
                p.disease, p.status,
                p.prescription, p.hospital_id);
    }

    fclose(file);
    fclose(temp);

    remove(PATIENT_FILE);
    rename("temp.txt", PATIENT_FILE);

    if (found)
        printf("Prescription updated successfully!\n");
    else
        printf("Patient not found!\n");
}



void update_treatment_status()
{
    int patient_id;
    printf("Enter Patient ID: ");
    patient_id = read_int();

    FILE *file = fopen(PATIENT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");

    if (!file || !temp)
    {
        if (file) fclose(file);
        if (temp) { fclose(temp); remove("temp.txt"); }
        printf("Patient data not found!\n");
        return;
    }

    struct Patient p;
    int found = 0;

    while (fscanf(file,
        "%d|%49[^|]|%d|%49[^|]|%19[^|]|%99[^|]|%d",
        &p.id, p.name, &p.age,
        p.disease, p.status,
        p.prescription, &p.hospital_id) == 7)
    {
        if (p.id == patient_id)
        {
            printf("Current status: %s\n", p.status);
            printf("Enter new status (Admitted/Discharged/Recovering/Critical): ");
            read_text(p.status, sizeof(p.status));
            found = 1;
        }

        fprintf(temp, "%d|%s|%d|%s|%s|%s|%d\n",
                p.id, p.name, p.age,
                p.disease, p.status,
                p.prescription, p.hospital_id);
    }

    fclose(file);
    fclose(temp);

    remove(PATIENT_FILE);
    rename("temp.txt", PATIENT_FILE);

    if (found)
        printf("Status updated successfully!\n");
    else
        printf("Patient not found!\n");
}


void add_doctor_data() 
{
    struct Doctor d;
    FILE *file;
    int valid, ch;

    printf("\n=== ADD NEW DOCTOR ===\n");

    // Doctor ID (unique)
    do {
        printf("Enter Doctor ID (unique): ");
        d.id = read_int();

        valid = 1;
        file = fopen(DOCTOR_FILE, "rb");
        if(file != NULL) {
            struct Doctor temp;
            while(fread(&temp, sizeof(struct Doctor), 1, file)) {
                if(temp.id == d.id) {
                    printf("Doctor ID already exists! Try another.\n");
                    valid = 0;
                    break;
                }
            }
            fclose(file);
        }
    } while(!valid);

    // Doctor Name
    printf("Enter Doctor Name: ");
    read_text(d.name, sizeof(d.name));

    // Specialization
    printf("Enter Specialization: ");
    read_text(d.specialization, sizeof(d.specialization));

    // Save to file
    file = fopen(DOCTOR_FILE, "ab");
    if(file == NULL) {
        printf("Error saving doctor data.\n");
        return;
    }
    fwrite(&d, sizeof(struct Doctor), 1, file);
    fclose(file);

    printf("Doctor added successfully!\n");
}

void view_patient_details() 
{
    FILE *file = fopen(PATIENT_FILE, "r");
    if (file == NULL) 
    {
        printf("No patient records found!\n");
        return;
    }

    printf("\n=== ALL PATIENTS ===\n");
    printf("ID\tName\t\tAge\tDisease\t\tStatus\t\tPrescription\t\tHospital ID\n");
    printf("-----------------------------------------------------------------------------------------------\n");

    struct Patient p;
    int count = 0;

    while (fscanf(file,
        "%d|%49[^|]|%d|%49[^|]|%19[^|]|%99[^|]|%d",
        &p.id,
        p.name,
        &p.age,
        p.disease,
        p.status,
        p.prescription,
        &p.hospital_id) == 7)
    {
        printf("%d\t%-15s\t%d\t%-15s\t%-12s\t%-20s\t%d\n",
               p.id,
               p.name,
               p.age,
               p.disease,
               p.status,
               p.prescription,
               p.hospital_id);
        count++;
    }

    fclose(file);

    if (count == 0)
        printf("No patients found!\n");
    else
        printf("Total patients: %d\n", count);
}


void register_patient()
{
    struct Patient p;
    FILE *file;
    int valid = 0;
    int ch;

    printf("\n=== PATIENT REGISTRATION ===\n");

    /* ---------- Patient ID ---------- */
    do
    {
        printf("Enter Patient ID (unique): ");
        p.id = read_int();

        valid = 1;
        file = fopen(PATIENT_FILE, "r");   // TEXT read
        if (file != NULL)
        {
            struct Patient temp;
            while (fscanf(file,
                "%d|%49[^|]|%d|%49[^|]|%19[^|]|%99[^|]|%d",
                &temp.id,
                temp.name,
                &temp.age,
                temp.disease,
                temp.status,
                temp.prescription,
                &temp.hospital_id) == 7)
            {
                if (temp.id == p.id)
                {
                    printf("Patient ID already exists!\n");
                    valid = 0;
                    break;
                }
            }
            fclose(file);
        }
    } while (!valid);

    /* ---------- Name ---------- */
    printf("Enter Patient Name: ");
    read_text(p.name, sizeof(p.name));

    /* ---------- Age ---------- */
    do
    {
        printf("Enter Age (0-120): ");
        p.age = read_int();
        valid = (p.age >= 0 && p.age <= 120);
        if (!valid) printf("Invalid age.\n");
    } while (!valid);

    /* ---------- Disease ---------- */
    printf("Enter Disease/Condition: ");
    read_text(p.disease, sizeof(p.disease));

    /* ---------- Status ---------- */
    printf("Enter Status (Admitted / Pending / Outpatient): ");
    read_text(p.status, sizeof(p.status));

    /* ---------- Prescription ---------- */
    strcpy(p.prescription, "Not prescribed yet");

    /* ---------- Hospital ID ---------- */
    do
    {
        printf("Enter Hospital ID for admission: ");
        p.hospital_id = read_int();
        valid = hospitalExists(p.hospital_id);
        if (!valid) printf("No hospital with this ID. Ask admin to add it first.\n");
    } while (!valid);

    /* ---------- Save (TEXT) ---------- */
    file = fopen(PATIENT_FILE, "a");   // TEXT append
    if (file == NULL)
    {
        printf("Error saving patient data.\n");
        return;
    }

    fprintf(file, "%d|%s|%d|%s|%s|%s|%d\n",
            p.id,
            p.name,
            p.age,
            p.disease,
            p.status,
            p.prescription,
            p.hospital_id);

    fclose(file);

    printf("Patient registered successfully!\n");
}


void view_profile() 
{
    int patient_id;
    printf("Enter your Patient ID: ");
    patient_id = read_int();

    FILE *file = fopen(PATIENT_FILE, "r");
    if (!file)
    {
        printf("Patient data not found!\n");
        return;
    }

    struct Patient p;
    int found = 0;

    while (fscanf(file,
        "%d|%49[^|]|%d|%49[^|]|%19[^|]|%99[^|]|%d",
        &p.id,
        p.name,
        &p.age,
        p.disease,
        p.status,
        p.prescription,
        &p.hospital_id) == 7)
    {
        if (p.id == patient_id)
        {
            printf("\n=== PATIENT PROFILE ===\n");
            printf("ID: %d\n", p.id);
            printf("Name: %s\n", p.name);
            printf("Age: %d\n", p.age);
            printf("Disease: %s\n", p.disease);
            printf("Status: %s\n", p.status);
            printf("Prescription: %s\n", p.prescription);
            printf("Hospital ID: %d\n", p.hospital_id);
            found = 1;
            break;
        }
    }

    fclose(file);

    if (!found)
        printf("Patient not found!\n");
}
void view_prescription() 
{
    int patient_id;
    printf("Enter your Patient ID: ");
    patient_id = read_int();

    FILE *file = fopen(PATIENT_FILE, "r");
    if (!file)
    {
        printf("Patient database not found!\n");
        return;
    }

    struct Patient p;
    int found = 0;

    while (fscanf(file,
        "%d|%49[^|]|%d|%49[^|]|%19[^|]|%99[^|]|%d",
        &p.id,
        p.name,
        &p.age,
        p.disease,
        p.status,
        p.prescription,
        &p.hospital_id) == 7)
    {
        if (p.id == patient_id)
        {
            printf("\n=== YOUR PRESCRIPTION ===\n");
            printf("Patient: %s\n", p.name);
            printf("Prescription: %s\n", p.prescription);
            printf("Prescribed for: %s\n", p.disease);
            found = 1;
            break;
        }
    }

    fclose(file);

    if (!found)
        printf("Patient not found!\n");
}
