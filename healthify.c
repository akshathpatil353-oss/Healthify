#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
    float weight;
    float height;
    float bmi;
    int steps;
    float sleepHours;
    int systolicBP;
    int diastolicBP;
    float bloodSugar;
    int heartRate;        
    float waterIntake;    
    char date[11];        
    int healthScore;      
} HealthProfile;

float calculateBMI(float weight, float height) {
    return weight / (height * height);
}

int calculateHealthScore(const HealthProfile *user) {
    int score = 100;

    // BMI
    if (user->bmi < 18.5 || user->bmi > 30) score -= 10;

    // Blood Pressure
    if (user->systolicBP < 90 || user->systolicBP > 130 || user->diastolicBP < 60 || user->diastolicBP > 90)
        score -= 10;

    // Blood Sugar
    if (user->bloodSugar < 70 || user->bloodSugar > 140)
        score -= 10;

    // Sleep
    if (user->sleepHours < 6 || user->sleepHours > 9)
        score -= 5;

    // Heart Rate
    if (user->heartRate < 50 || user->heartRate > 100)
        score -= 5;

    return score;
}

void getHealthData(HealthProfile *user) {
    printf("Enter the date (YYYY-MM-DD): ");
    scanf(" %10s", user->date);

    printf("Enter your name: ");
    scanf(" %[^\n]", user->name);

    printf("Enter your age: ");
    scanf("%d", &user->age);

    printf("Enter your weight (in kg): ");
    scanf("%f", &user->weight);

    printf("Enter your height (in meters): ");
    scanf("%f", &user->height);

    user->bmi = calculateBMI(user->weight, user->height);

    printf("Enter today's steps: ");
    scanf("%d", &user->steps);

    printf("Enter hours of sleep last night: ");
    scanf("%f", &user->sleepHours);

    printf("Enter your systolic blood pressure (mmHg): ");
    scanf("%d", &user->systolicBP);

    printf("Enter your diastolic blood pressure (mmHg): ");
    scanf("%d", &user->diastolicBP);

    printf("Enter your blood sugar level (mg/dL): ");
    scanf("%f", &user->bloodSugar);

    printf("Enter your resting heart rate (bpm): ");
    scanf("%d", &user->heartRate);

    printf("Enter water intake today (liters): ");
    scanf("%f", &user->waterIntake);

    user->healthScore = calculateHealthScore(user);
}

void displayHealthData(const HealthProfile *user) {
    printf("\n--- Health Summary ---\n");
    printf("Date: %s\n", user->date);
    printf("Name: %s\n", user->name);
    printf("Age: %d\n", user->age);
    printf("Weight: %.2f kg\n", user->weight);
    printf("Height: %.2f m\n", user->height);
    printf("BMI: %.2f\n", user->bmi);
    printf("Steps Today: %d\n", user->steps);
    printf("Sleep Hours Last Night: %.1f\n", user->sleepHours);
    printf("Resting Heart Rate: %d bpm\n", user->heartRate);
    printf("Water Intake: %.1f L\n", user->waterIntake);
    printf("Health Score: %d/100\n", user->healthScore);

    if (user->bmi < 18.5)
        printf("BMI Category: Underweight\n");
    else if (user->bmi < 25)
        printf("BMI Category: Normal\n");
    else if (user->bmi < 30)
        printf("BMI Category: Overweight\n");
    else
        printf("BMI Category: Obese\n");

    // Blood Pressure
    printf("Blood Pressure: %d/%d mmHg\n", user->systolicBP, user->diastolicBP);
    if (user->systolicBP < 90 || user->diastolicBP < 60)
        printf("Alert: Blood Pressure is too low!\n");
    else if (user->systolicBP > 130 || user->diastolicBP > 90)
        printf("Alert: Blood Pressure is too high!\n");
    else
        printf("Blood Pressure is normal.\n");

    // Blood Sugar
    printf("Blood Sugar Level: %.1f mg/dL\n", user->bloodSugar);
    if (user->bloodSugar < 70)
        printf("Alert: Blood sugar is too low!\n");
    else if (user->bloodSugar > 140)
        printf("Alert: Blood sugar is too high!\n");
    else
        printf("Blood sugar is normal.\n");
}

void saveToFile(const HealthProfile *user) {
    FILE *file = fopen("health_log.txt", "a");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    // Check if file is empty to write header
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    if (size == 0) {
        fprintf(file, "Date,Name,Age,Weight,Height,BMI,Steps,SleepHours,SystolicBP,DiastolicBP,BloodSugar,HeartRate,WaterIntake,HealthScore\n");
    }

    fprintf(file, "%s,%s,%d,%.2f,%.2f,%.2f,%d,%.1f,%d,%d,%.1f,%d,%.1f,%d\n",
            user->date, user->name, user->age, user->weight, user->height, user->bmi,
            user->steps, user->sleepHours, user->systolicBP, user->diastolicBP,
            user->bloodSugar, user->heartRate, user->waterIntake, user->healthScore);

    fclose(file);
    printf("Health data saved to health_log.txt\n");
}

int main() {
    HealthProfile user;

    getHealthData(&user);
    displayHealthData(&user);
    saveToFile(&user);

    return 0;
}
