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
double predict(Line line, double hours) {
    return line.k * hours + line.b;
}

void draw_plot(Line line, Pair data[], int n) {
    char canvas[15][40];
    for (int i = 0; i < 15; i++)
        for (int j = 0; j < 40; j++)
            canvas[i][j] = ' ';

    for (int j = 0; j < 40; j++) {
        double x = j * 0.4;
        double y = predict(line, x);
        int i = 14 - (int)(y / 7.0);
        if (i >= 0 && i < 15) canvas[i][j] = '.';
    }

    for (int k = 0; k < n; k++) {
        int j = (int)(data[k].hours / 0.4);
        int i = 14 - (int)(data[k].score / 7.0);
        if (i >= 0 && i < 15 && j >= 0 && j < 40) canvas[i][j] = '*';
    }

    printf("\nГрафик ('*' - данные, '.' - прямая):\n");
    for (int i = 0; i < 15; i++) {
        printf("|");
        for (int j = 0; j < 40; j++) putchar(canvas[i][j]);
        printf("\n");
    }
    printf("+----------------------------------------\n");
}

int main() {
    Pair data[MAX_SIZE];
    Pair test[MAX_SIZE];

    int n_data = read_file("data.txt", data);
    int n_test = read_file("test.txt", test);

    if (n_data == 0 || n_test == 0) return 1;

    Line line = calc_mnk(data, n_data);

    FILE *rep = fopen("report.txt", "w");

    printf("пар в data.txt: %d\n", n_data);
    printf("прямая: балл = %.1f * часы + %.1f\n", line.k, line.b);
    printf("часы\tпрогноз\tфакт\tошибка\n");

    if (rep) {
        fprintf(rep, "пар в data.txt: %d\n", n_data);
        fprintf(rep, "прямая: балл = %.1f * часы + %.1f\n", line.k, line.b);
        fprintf(rep, "часы\tпрогноз\tфакт\tошибка\n");
    }

    double sum_err = 0;
    for (int i = 0; i < n_test; i++) {
        double pred = predict(line, test[i].hours);
        double err = fabs(pred - test[i].score);
        sum_err += err;

        printf("%.0f\t%.1f\t%.0f\t%.1f\n", test[i].hours, pred, test[i].score, err);
        if (rep) fprintf(rep, "%.0f\t%.1f\t%.0f\t%.1f\n", test[i].hours, pred, test[i].score, err);
    }

    double avg_err = sum_err / n_test;
    double check10 = predict(line, 10.0);

    printf("средняя ошибка %.1f балла\n", avg_err);
    printf("проверка: 10 часов -> %.1f балла\n", check10);

    if (rep) {
        fprintf(rep, "средняя ошибка %.1f балла\n", avg_err);
        fprintf(rep, "проверка: 10 часов -> %.1f балла\n", check10);
        fclose(rep);
    }

    draw_plot(line, data, n_data);

    return 0;
}