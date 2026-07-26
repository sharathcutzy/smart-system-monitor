#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h> 
#include <conio.h> 

#define HISTORY_SIZE 10 

#define COLOR_GREEN 10
#define COLOR_YELLOW 14
#define COLOR_RED 12
#define COLOR_WHITE 15

void set_color(int text_color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, text_color);
}

void reset_cursor() {
    printf("\033[1;1H"); 
}

typedef struct {
    int warn_level;        
    int crit_level;        
} SystemConfig;

float predict_exhaustion(float data[2][HISTORY_SIZE], int n) {
    float sumX = 0, sumY = 0, sumXY = 0, sumX2 = 0;
    for (int i = 0; i < n; i++) {
        sumX += data[0][i];           
        sumY += data[1][i];           
        sumXY += data[0][i] * data[1][i];
        sumX2 += data[0][i] * data[0][i];
    }
    float denominator = (n * sumX2 - sumX * sumX);
    if (denominator == 0) return 0; 

    float m = (n * sumXY - sumX * sumY) / denominator;
    float c = (sumY - m * sumX) / n;

    if (m <= 0) return -1; 
    return (100.0f - c) / m;
}

uint64_t FileTimeToInt64(const FILETIME* ft) {
    ULARGE_INTEGER u;
    u.LowPart = ft->dwLowDateTime;
    u.HighPart = ft->dwHighDateTime;
    return u.QuadPart;
}

int main() {
    float stats_matrix[2][HISTORY_SIZE]; 
    char alert_msg[50]; 
    int count = 0; 
    int prev_ram_usage = 0; 
    
    SystemConfig config;
    config.warn_level = 60;
    config.crit_level = 85;

    set_color(COLOR_WHITE);
    printf("========================================\n");
    printf("   AI SYSTEM MONITOR - INITIALIZING\n");
    printf("========================================\n");
    Sleep(1000); 
    system("cls"); 

    FILETIME prevIdleTime, prevKernelTime, prevUserTime;
    GetSystemTimes(&prevIdleTime, &prevKernelTime, &prevUserTime);

    while (1) {
        // 1. RAM SENSOR 
        MEMORYSTATUSEX statex;
        statex.dwLength = sizeof(statex);
        GlobalMemoryStatusEx(&statex);
        int current_ram_usage = statex.dwMemoryLoad; 

        // 2. CPU SENSOR 
        FILETIME idleTime, kernelTime, userTime;
        GetSystemTimes(&idleTime, &kernelTime, &userTime);

        uint64_t sysIdle   = FileTimeToInt64(&idleTime) - FileTimeToInt64(&prevIdleTime);
        uint64_t sysKernel = FileTimeToInt64(&kernelTime) - FileTimeToInt64(&prevKernelTime);
        uint64_t sysUser   = FileTimeToInt64(&userTime) - FileTimeToInt64(&prevUserTime);

        uint64_t sysTotal = sysKernel + sysUser;
        int current_cpu_usage = 0;
        if (sysTotal > 0) {
            current_cpu_usage = (int)((sysTotal - sysIdle) * 100.0 / sysTotal);
        }

        prevIdleTime = idleTime;
        prevKernelTime = kernelTime;
        prevUserTime = userTime;

        // 3. SSD SENSOR
        ULARGE_INTEGER freeBytes, totalBytes, totalFreeBytes;
        int current_disk_usage = 0;
        if (GetDiskFreeSpaceExA("C:\\", &freeBytes, &totalBytes, &totalFreeBytes)) {
            current_disk_usage = (int)(((totalBytes.QuadPart - totalFreeBytes.QuadPart) * 100.0) / totalBytes.QuadPart);
        }

        // 4. HEURISTIC SPIKE DETECTION & PROCESS SNIPER
        int anomaly_flag = 0;
        char culprit[50] = "None"; // Default to None

        if (count > 1) {
            if ((current_ram_usage - prev_ram_usage) >= 15) {
                anomaly_flag = 1;
                
                // NEW: Open a pipeline to Windows PowerShell to find the memory hog!
                FILE *cmd = _popen("powershell -command \"(Get-Process | Sort-Object WS -Descending | Select-Object -First 1).Name\"", "r");
                if (cmd != NULL) {
                    if (fgets(culprit, sizeof(culprit), cmd) != NULL) {
                        // Strip the invisible newline character from the end of the text
                        size_t len = strlen(culprit);
                        if (len > 0 && culprit[len-1] == '\n') culprit[len-1] = '\0';
                    }
                    _pclose(cmd); // Close the pipeline
                }
            }
        }
        prev_ram_usage = current_ram_usage; 

        if (count < HISTORY_SIZE) {
            stats_matrix[0][count] = (float)count;
            stats_matrix[1][count] = (float)current_ram_usage; 
        } else {
            for (int i = 0; i < HISTORY_SIZE - 1; i++) {
                stats_matrix[1][i] = stats_matrix[1][i + 1];
            }
            stats_matrix[1][HISTORY_SIZE - 1] = (float)current_ram_usage; 
        }
        count++; 

        // 5. FILE I/O - Writing 6 columns to CSV!
        FILE *log_file = fopen("system_log.csv", "a"); 
        if (log_file != NULL) {
            if (count == 1) {
                fprintf(log_file, "Time_Seconds,CPU_Usage_Percent,RAM_Usage_Percent,Disk_Usage_Percent,Anomaly_Flag,Top_Process\n");
            }
            // Notice the %s at the end to print the string name of the program
            fprintf(log_file, "%d,%d,%d,%d,%d,%s\n", count, current_cpu_usage, current_ram_usage, current_disk_usage, anomaly_flag, culprit);
            fclose(log_file); 
        }

        if (current_ram_usage > config.crit_level || current_cpu_usage > config.crit_level) {
            strcpy(alert_msg, "CRITICAL: HIGH LOAD");
        } else if (current_ram_usage > config.warn_level || current_cpu_usage > config.warn_level) {
            strcpy(alert_msg, "WARNING: MODERATE LOAD");
        } else {
            strcpy(alert_msg, "SYSTEM HEALTHY");
        }

        // --- UI RENDERING ---
        reset_cursor(); 
        set_color(COLOR_WHITE); 
        printf("========================================\n");
        printf("   AI SYSTEM MONITOR (WINDOWS)        \n");
        printf("========================================\n");
        
        printf("Status: ");
        if (current_ram_usage > config.crit_level || current_cpu_usage > config.crit_level) set_color(COLOR_RED);
        else if (current_ram_usage > config.warn_level || current_cpu_usage > config.warn_level) set_color(COLOR_YELLOW);
        else set_color(COLOR_GREEN);
        printf("%-30s\n\n", alert_msg); 
        set_color(COLOR_WHITE); 
        
        printf("CPU Usage: %d%%    \n", current_cpu_usage);
        if (current_cpu_usage > config.crit_level) set_color(COLOR_RED);
        else if (current_cpu_usage > config.warn_level) set_color(COLOR_YELLOW);
        else set_color(COLOR_GREEN);
        printf("CPU Gauge: [");
        for (int i = 0; i < 20; i++) {
            if (i < current_cpu_usage / 5) printf("|");
            else printf("-");
        }
        printf("]\n");
        set_color(COLOR_WHITE); 

        printf("RAM Usage: %d%%    \n", current_ram_usage);
        if (current_ram_usage > config.crit_level) set_color(COLOR_RED);
        else if (current_ram_usage > config.warn_level) set_color(COLOR_YELLOW);
        else set_color(COLOR_GREEN);
        printf("RAM Gauge: [");
        for (int i = 0; i < 20; i++) {
            if (i < current_ram_usage / 5) printf("#");
            else printf("-");
        }
        printf("]\n");
        set_color(COLOR_WHITE); 

        printf("SSD (C:\\): %d%%    \n", current_disk_usage);
        if (current_disk_usage > config.crit_level) set_color(COLOR_RED);
        else if (current_disk_usage > config.warn_level) set_color(COLOR_YELLOW);
        else set_color(COLOR_GREEN);
        printf("SSD Gauge: [");
        for (int i = 0; i < 20; i++) {
            if (i < current_disk_usage / 5) printf("=");
            else printf("-");
        }
        printf("]\n");
        set_color(COLOR_WHITE); 

        printf("\nSecurity status: ");
        if (anomaly_flag) {
            set_color(COLOR_RED);
            printf("⚠️ ANOMALY DETECTED -> Culprit: %s.exe\n", culprit);
        } else {
            set_color(COLOR_GREEN);
            printf("No abnormal process spikes detected               \n");
        }
        set_color(COLOR_WHITE);

        if (count >= 5) {
            float time_left = predict_exhaustion(stats_matrix, count > HISTORY_SIZE ? HISTORY_SIZE : count);
            if (time_left > 0) {
                set_color(COLOR_YELLOW);
                printf("\n[AI PREDICTION]                                \n");
                printf("Trend: RAM is increasing.                      \n");
                printf("Est. Time until 100%% RAM usage: %.2f seconds  \n", time_left);
            } else {
                set_color(COLOR_GREEN);
                printf("\n[AI PREDICTION]                                \n");
                printf("Trend: Usage is stable.                        \n");
                printf("                                               \n"); 
            }
        }
        set_color(COLOR_WHITE); 

        printf("\nPress 'q' to safely stop monitoring.           \n");
        
        if (_kbhit()) { 
            char key = _getch(); 
            if (key == 'q' || key == 'Q') {
                reset_cursor();
                set_color(COLOR_YELLOW);
                printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n"); 
                printf("[SYSTEM] Gracefully shutting down...\n");
                printf("[SYSTEM] Data safely saved to system_log.csv.\n");
                set_color(COLOR_WHITE);
                break; 
            }
            // SIMULATION TRIGGER: Press 'a' to fake a 20% RAM spike
            if (key == 'a' || key == 'A') {
                prev_ram_usage = current_ram_usage - 20; 
            }
        }

        Sleep(1000); 
    }

    return 0;
}