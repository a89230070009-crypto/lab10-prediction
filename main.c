#include <stdio.h>
#include <math.h>

#define MAX_SIZE 100

// Структура для хранения пары (часы, балл)
typedef struct {
    double hours;
    double score;
} Pair;

// Структура для прямой: балл = k * часы + b
typedef struct {
    double k;
    double b;
} Line;

int read_file(const char *filename, Pair arr[]) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Не удалось открыть файл %s\n", filename);
        return 0;
    }
    int count = 0;
    while (count < MAX_SIZE && fscanf(f, "%lf %lf", &arr[count].hours, &arr[count].score) == 2) {
        count++;
    }
    fclose(f);
    return count;
}

Line calc_mnk(Pair data[], int n) {
    double sum_x = 0, sum_y = 0, sum_xy = 0, sum_xx = 0;
    for (int i = 0; i < n; i++) {
        sum_x += data[i].hours;
        sum_y += data[i].score;
        sum_xy += data[i].hours * data[i].score;
        sum_xx += data[i].hours * data[i].hours;
    }
    Line res;
    res.k = (n * sum_xy - sum_x * sum_y) / (n * sum_xx - sum_x * sum_x);
    res.b = (sum_y - res.k * sum_x) / n;
    return res;
}
