#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_DEVICES 50
#define MAX_ROOMS 10
#define MAX_USERS 5
#define SCHEDULE_SLOTS 10
#define FILENAME "home_automation.dat"

typedef struct {
    int device_id;
    char name[30];
    char type[20];
    char room[20];
    int status;
    float power_consumption;
    int automation_mode;
    char last_activated[20];
} Device;

typedef struct {
    char room_name[20];
    int device_count;
    float total_power;
    int motion_detected;
    float temperature;
    float humidity;
} Room;

typedef struct {
    int schedule_id;
    int device_id;
    char action[10];
    char time[6];
    int days[7];
    int is_active;
} Schedule;

typedef struct {
    char username[20];
    char password[20];
    int access_level;
} User;

Device devices[MAX_DEVICES];
Room rooms[MAX_ROOMS];
Schedule schedules[SCHEDULE_SLOTS];
User users[MAX_USERS];
int device_count = 0;
int room_count = 0;
int schedule_count = 0;
int user_count = 0;
int current_user = -1;

void display_menu();
void login_system();
void add_device();
void control_device();
void view_devices();
void add_room();
void view_rooms();
void add_schedule();
void view_schedules();
void simulate_sensors();
void energy_report();
void automation_engine();
void save_system();
void load_system();
void get_current_time(char *time_str);

float read_temperature() { return 20.0 + (rand() % 150) / 10.0; }
float read_humidity() { return 30.0 + (rand() % 500) / 10.0; }
int read_motion() { return rand() % 2; }

int main() {
    srand(time(NULL));
    load_system();
    
    printf("Smart Home Automation System\n");
    printf("============================\n");
    
    login_system();
    
    int choice;
    do {
        display_menu();
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: add_device(); break;
            case 2: control_device(); break;
            case 3: view_devices(); break;
            case 4: add_room(); break;
            case 5: view_rooms(); break;
            case 6: add_schedule(); break;
            case 7: view_schedules(); break;
            case 8: simulate_sensors(); break;
            case 9: energy_report(); break;
            case 10: automation_engine(); break;
            case 11: save_system(); break;
            case 0: 
                printf("Goodbye! Saving system...\n");
                save_system();
                break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 0);
    
    return 0;
}

void display_menu() {
    printf("\nMain Menu:\n");
    printf("1. Add Device\n");
    printf("2. Control Device\n");
    printf("3. View Devices\n");
    printf("4. Add Room\n");
    printf("5. View Rooms\n");
    printf("6. Add Schedule\n");
    printf("7. View Schedules\n");
    printf("8. Simulate Sensors\n");
    printf("9. Energy Report\n");
    printf("10. Automation Engine\n");
    printf("11. Save System\n");
    printf("0. Exit\n");
}

void login_system() {
    char username[20], password[20];
    
    printf("\nSmart Home Login\n");
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);
    
    for(int i = 0; i < user_count; i++) {
        if(strcmp(users[i].username, username) == 0 && 
           strcmp(users[i].password, password) == 0) {
            current_user = i;
            printf("Welcome back, %s!\n", username);
            return;
        }
    }
    
    if(user_count == 0) {
        strcpy(users[0].username, "admin");
        strcpy(users[0].password, "admin123");
        users[0].access_level = 2;
        user_count = 1;
        current_user = 0;
        printf("Default admin account created. Welcome!\n");
    } else {
        printf("Login failed!\n");
        exit(1);
    }
}

void add_device() {
    if(device_count >= MAX_DEVICES) {
        printf("Cannot add more devices!\n");
        return;
    }
    
    Device new_device;
    new_device.device_id = device_count + 1;
    
    printf("Add New Device\n");
    printf("Device Name: ");
    scanf(" %[^\n]", new_device.name);
    printf("Device Type (light/fan/ac/tv/sensor): ");
    scanf("%s", new_device.type);
    printf("Room: ");
    scanf("%s", new_device.room);
    printf("Power Consumption (watts): ");
    scanf("%f", &new_device.power_consumption);
    
    new_device.status = 0;
    new_device.automation_mode = 0;
    strcpy(new_device.last_activated, "Never");
    
    devices[device_count++] = new_device;
    printf("Device added successfully! ID: %d\n", new_device.device_id);
}

void control_device() {
    if(device_count == 0) {
        printf("No devices available!\n");
        return;
    }
    
    int device_id, action;
    printf("Enter Device ID to control: ");
    scanf("%d", &device_id);
    
    for(int i = 0; i < device_count; i++) {
        if(devices[i].device_id == device_id) {
            printf("Device: %s (%s)\n", devices[i].name, devices[i].type);
            printf("Current Status: %s\n", devices[i].status ? "ON" : "OFF");
            printf("1. Turn ON\n2. Turn OFF\n3. Toggle Automation\nChoice: ");
            scanf("%d", &action);
            
            if(action == 1) {
                devices[i].status = 1;
                get_current_time(devices[i].last_activated);
                printf("Device turned ON\n");
            } else if(action == 2) {
                devices[i].status = 0;
                printf("Device turned OFF\n");
            } else if(action == 3) {
                devices[i].automation_mode = !devices[i].automation_mode;
                printf("Automation %s\n", devices[i].automation_mode ? "ENABLED" : "DISABLED");
            }
            return;
        }
    }
    printf("Device not found!\n");
}

void view_devices() {
    if(device_count == 0) {
        printf("No devices found!\n");
        return;
    }
    
    printf("\nAll Devices:\n");
    printf("========================================================================\n");
    printf("ID  | Name               | Type    | Room      | Status | Power | Auto\n");
    printf("========================================================================\n");
    
    for(int i = 0; i < device_count; i++) {
        printf("%-3d | %-17s | %-7s | %-9s | %-6s | %-5.1f | %s\n",
               devices[i].device_id,
               devices[i].name,
               devices[i].type,
               devices[i].room,
               devices[i].status ? "ON" : "OFF",
               devices[i].power_consumption,
               devices[i].automation_mode ? "Yes" : "No");
    }
}

void add_room() {
    if(room_count >= MAX_ROOMS) {
        printf("Cannot add more rooms!\n");
        return;
    }
    
    printf("Add New Room\n");
    printf("Room Name: ");
    scanf(" %[^\n]", rooms[room_count].room_name);
    
    rooms[room_count].device_count = 0;
    rooms[room_count].total_power = 0;
    rooms[room_count].motion_detected = 0;
    rooms[room_count].temperature = read_temperature();
    rooms[room_count].humidity = read_humidity();
    
    room_count++;
    printf("Room added successfully!\n");
}

void view_rooms() {
    if(room_count == 0) {
        printf("No rooms found!\n");
        return;
    }
    
    printf("\nAll Rooms:\n");
    printf("==============================================================\n");
    printf("Room Name       | Devices | Power | Motion | Temp | Humidity\n");
    printf("==============================================================\n");
    
    for(int i = 0; i < room_count; i++) {
        int room_devices = 0;
        float room_power = 0;
        
        for(int j = 0; j < device_count; j++) {
            if(strcmp(devices[j].room, rooms[i].room_name) == 0) {
                room_devices++;
                if(devices[j].status) {
                    room_power += devices[j].power_consumption;
                }
            }
        }
        
        printf("%-15s | %-7d | %-5.1f | %-6s | %-4.1f | %-4.1f%%\n",
               rooms[i].room_name,
               room_devices,
               room_power,
               rooms[i].motion_detected ? "Yes" : "No",
               rooms[i].temperature,
               rooms[i].humidity);
    }
}

void add_schedule() {
    if(schedule_count >= SCHEDULE_SLOTS) {
        printf("Cannot add more schedules!\n");
        return;
    }
    
    Schedule new_schedule;
    new_schedule.schedule_id = schedule_count + 1;
    
    printf("Add New Schedule\n");
    printf("Device ID: ");
    scanf("%d", &new_schedule.device_id);
    printf("Action (on/off): ");
    scanf("%s", new_schedule.action);
    printf("Time (HH:MM): ");
    scanf("%s", new_schedule.time);
    
    printf("Repeat days (1-7, 0 to finish):\n");
    int day, day_count = 0;
    for(int i = 0; i < 7; i++) new_schedule.days[i] = 0;
    
    while(day_count < 7) {
        printf("Day %d: ", day_count + 1);
        scanf("%d", &day);
        if(day == 0) break;
        if(day >= 1 && day <= 7) {
            new_schedule.days[day-1] = 1;
            day_count++;
        }
    }
    
    new_schedule.is_active = 1;
    schedules[schedule_count++] = new_schedule;
    printf("Schedule added successfully!\n");
}

void view_schedules() {
    if(schedule_count == 0) {
        printf("No schedules found!\n");
        return;
    }
    
    printf("\nAll Schedules:\n");
    printf("====================================================\n");
    printf("ID  | Device | Action | Time  | Days       | Active\n");
    printf("====================================================\n");
    
    for(int i = 0; i < schedule_count; i++) {
        char days_str[50] = "";
        for(int j = 0; j < 7; j++) {
            if(schedules[i].days[j]) {
                char day_char[3];
                sprintf(day_char, "%d ", j+1);
                strcat(days_str, day_char);
            }
        }
        
        printf("%-3d | %-6d | %-6s | %-5s | %-10s | %s\n",
               schedules[i].schedule_id,
               schedules[i].device_id,
               schedules[i].action,
               schedules[i].time,
               days_str,
               schedules[i].is_active ? "Yes" : "No");
    }
}

void simulate_sensors() {
    if(room_count == 0) {
        printf("No rooms to simulate!\n");
        return;
    }
    
    printf("\nSensor Simulation:\n");
    printf("Updating room sensor data...\n");
    
    for(int i = 0; i < room_count; i++) {
        rooms[i].temperature = read_temperature();
        rooms[i].humidity = read_humidity();
        rooms[i].motion_detected = read_motion();
        
        printf("%s: %.1fC, %.1f%%, Motion: %s\n",
               rooms[i].room_name,
               rooms[i].temperature,
               rooms[i].humidity,
               rooms[i].motion_detected ? "Detected" : "None");
    }
    
    automation_engine();
}

void energy_report() {
    if(device_count == 0) {
        printf("No devices for energy report!\n");
        return;
    }
    
    float total_power = 0;
    float active_power = 0;
    int active_devices = 0;
    
    for(int i = 0; i < device_count; i++) {
        total_power += devices[i].power_consumption;
        if(devices[i].status) {
            active_power += devices[i].power_consumption;
            active_devices++;
        }
    }
    
    printf("\nEnergy Consumption Report:\n");
    printf("==========================\n");
    printf("Total Devices: %d\n", device_count);
    printf("Active Devices: %d\n", active_devices);
    printf("Total Installed Power: %.1fW\n", total_power);
    printf("Current Power Usage: %.1fW\n", active_power);
    printf("Usage Percentage: %.1f%%\n", (active_power / total_power) * 100);
    
    printf("\nDevices by Power Consumption:\n");
    for(int i = 0; i < device_count; i++) {
        printf("%s: %.1fW (%s)\n", 
               devices[i].name, 
               devices[i].power_consumption,
               devices[i].status ? "ON" : "OFF");
    }
}

void automation_engine() {
    printf("\nRunning Automation Engine...\n");
    int actions_taken = 0;
    
    for(int i = 0; i < room_count; i++) {
        for(int j = 0; j < device_count; j++) {
            if(strcmp(devices[j].room, rooms[i].room_name) == 0 && 
               devices[j].automation_mode) {
                
                if(strcmp(devices[j].type, "light") == 0) {
                    int new_status = rooms[i].motion_detected;
                    if(devices[j].status != new_status) {
                        devices[j].status = new_status;
                        if(new_status) get_current_time(devices[j].last_activated);
                        printf("Automated %s: %s (Motion: %s)\n", 
                               devices[j].name,
                               new_status ? "ON" : "OFF",
                               rooms[i].motion_detected ? "Yes" : "No");
                        actions_taken++;
                    }
                }
                
                else if(strcmp(devices[j].type, "ac") == 0) {
                    if(rooms[i].temperature > 25.0 && !devices[j].status) {
                        devices[j].status = 1;
                        get_current_time(devices[j].last_activated);
                        printf("Automated %s: ON (Temperature: %.1fC)\n", 
                               devices[j].name, rooms[i].temperature);
                        actions_taken++;
                    } else if(rooms[i].temperature < 22.0 && devices[j].status) {
                        devices[j].status = 0;
                        printf("Automated %s: OFF (Temperature: %.1fC)\n", 
                               devices[j].name, rooms[i].temperature);
                        actions_taken++;
                    }
                }
            }
        }
    }
    
    if(actions_taken == 0) {
        printf("No automation actions required.\n");
    }
}

void save_system() {
    FILE *file = fopen(FILENAME, "wb");
    if(file == NULL) {
        printf("Error saving system!\n");
        return;
    }
    
    fwrite(&device_count, sizeof(int), 1, file);
    fwrite(&room_count, sizeof(int), 1, file);
    fwrite(&schedule_count, sizeof(int), 1, file);
    fwrite(&user_count, sizeof(int), 1, file);
    fwrite(devices, sizeof(Device), device_count, file);
    fwrite(rooms, sizeof(Room), room_count, file);
    fwrite(schedules, sizeof(Schedule), schedule_count, file);
    fwrite(users, sizeof(User), user_count, file);
    
    fclose(file);
    printf("System saved successfully!\n");
}

void load_system() {
    FILE *file = fopen(FILENAME, "rb");
    if(file == NULL) {
        printf("No previous system data found.\n");
        return;
    }
    
    fread(&device_count, sizeof(int), 1, file);
    fread(&room_count, sizeof(int), 1, file);
    fread(&schedule_count, sizeof(int), 1, file);
    fread(&user_count, sizeof(int), 1, file);
    fread(devices, sizeof(Device), device_count, file);
    fread(rooms, sizeof(Room), room_count, file);
    fread(schedules, sizeof(Schedule), schedule_count, file);
    fread(users, sizeof(User), user_count, file);
    
    fclose(file);
    printf("System loaded: %d devices, %d rooms, %d schedules\n", 
           device_count, room_count, schedule_count);
}

void get_current_time(char *time_str) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(time_str, "%02d:%02d:%02d", 
            tm.tm_hour, tm.tm_min, tm.tm_sec);
}
