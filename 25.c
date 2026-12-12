#include <stdio.h>
#include <math.h>
#include <locale.h>

int r10(int tmax);
double rdbl(double dmin, double dmax);
void r10m(int *arr, int n, int tmax);
void rdblm(double *arr, int n, double dm);
int *sort33(int *start, int *end, int k);

int main() {
    setlocale(LC_ALL, "Russian");
    srand(1u);

    int choice;
    do {
        printf("\nМеню:\n");
        printf("1 - Угадай число и игра\n");
        printf("2 - Генерация случайных чисел\n");
        printf("3 - Гистограмма частоты\n");
        printf("4 - Индивидуальное задание (вариант 33)\n");
        printf("0 - Выход\n");
        printf("Выбор: ");

        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода.\n");
            return 1;
        }

        if (choice == 1) {
            int m = 1 + rand() % 10;
            int k;
            printf("Загадано число от 1 до 10. Введите число: ");
            if (scanf("%d", &k) != 1) {
                printf("Ошибка ввода.\n");
                return 1;
            }
            if (k == m) {
                printf("Верно, вы угадали число %d.\n", m);
            } else {
                printf("Неверно, было загадано число %d.\n", m);
            }

            /* Игра в кости */
            int player = 1 + rand() % 6;
            int comp = 1 + rand() % 6;
            printf("Кости: вы %d, компьютер %d.\n", player, comp);
            if (player > comp) {
                printf("Вы выиграли.\n");
            } else if (player < comp) {
                printf("Компьютер выиграл.\n");
            } else {
                printf("Ничья.\n");
            }
        } else if (choice == 2) {
            int tmax, n;
            double dmin, dmax, dm;
            int arr_int[100];
            double arr_dbl[100];

            printf("Введите tmax (> 0): ");
            if (scanf("%d", &tmax) != 1 || tmax <= 0) {
                printf("Некорректное значение tmax.\n");
                return 1;
            }
            printf("Одно число (1..tmax): %d\n", r10(tmax));

            printf("Введите dmin и dmax: ");
            if (scanf("%lf %lf", &dmin, &dmax) != 2 || dmin > dmax) {
                printf("Некорректный диапазон.\n");
                return 1;
            }
            printf("Вещественное число: %.4lf\n", rdbl(dmin, dmax));

            printf("Введите количество элементов n (1..100): ");
            if (scanf("%d", &n) != 1 || n < 1 || n > 100) {
                printf("Некорректный размер n.\n");
                return 1;
            }
            r10m(arr_int, n, tmax);
            printf("Массив целых чисел: ");
            for (int i = 0; i < n; i++) {
                printf("%d ", arr_int[i]);
            }
            printf("\n");

            printf("Введите dm (> 0): ");
            if (scanf("%lf", &dm) != 1 || dm <= 0.0) {
                printf("Некорректное значение dm.\n");
                return 1;
            }
            rdblm(arr_dbl, n, dm);
            printf("Массив вещественных чисел: ");
            for (int i = 0; i < n; i++) {
                printf("%.2lf ", arr_dbl[i]);
            }
            printf("\n");
        } else if (choice == 3) {
            int k_val, n_val, r_max;
            int arr_hist[100];
            int counter[100];

            printf("Введите K (1..100): ");
            if (scanf("%d", &k_val) != 1 || k_val < 1 || k_val > 100) {
                printf("Некорректное значение K.\n");
                return 1;
            }
            for (int i = 0; i < k_val; i++) {
                counter[i] = 0;
            }

            printf("Введите N (1..100): ");
            if (scanf("%d", &n_val) != 1 || n_val < 1 || n_val > 100) {
                printf("Некорректное значение N.\n");
                return 1;
            }

            r10m(arr_hist, n_val, k_val);
            for (int i = 0; i < n_val; i++) {
                int idx = arr_hist[i] - 1;
                if (idx >= 0 && idx < k_val) {
                    counter[idx]++;
                }
            }

            int nmax = 0;
            for (int i = 1; i < k_val; i++) {
                if (counter[i] > counter[nmax]) {
                    nmax = i;
                }
            }

            printf("Введите R (1..50): ");
            if (scanf("%d", &r_max) != 1 || r_max < 1 || r_max > 50) {
                printf("Некорректное значение R.\n");
                return 1;
            }

            printf("\nГистограмма:\n");
            for (int i = 0; i < k_val; i++) {
                int stars = 0;
                if (counter[nmax] > 0) {
                    double norm = (double)counter[i] / (double)counter[nmax] * r_max;
                    if (norm >= 0.0) {
                        stars = (int)(norm + 0.5);
                    } else {
                        stars = (int)(norm - 0.5);
                    }
                }
                printf("%2d (%2d): ", i + 1, counter[i]);
                for (int s = 0; s < stars; s++) {
                    printf("*");
                }
                printf("\n");
            }
        } else if (choice == 4) {
            int n_el, k_step;
            int data[100];

            printf("Введите размер массива (1..100): ");
            if (scanf("%d", &n_el) != 1 || n_el < 1 || n_el > 100) {
                printf("Некорректный размер.\n");
                return 1;
            }

            printf("Введите %d целых чисел:\n", n_el);
            for (int i = 0; i < n_el; i++) {
                if (scanf("%d", &data[i]) != 1) {
                    printf("Ошибка ввода.\n");
                    return 1;
                }
            }

            printf("Введите шаг k (> 0): ");
            if (scanf("%d", &k_step) != 1 || k_step <= 0) {
                printf("Некорректный шаг k.\n");
                return 1;
            }

            int *res = sort33(data, data + n_el, k_step);
            if (res == 0) {
                printf("Ошибка параметров.\n");
                return 1;
            }

            printf("Результат:\n");
            for (int i = 0; i < n_el; i++) {
                printf("%d ", res[i]);
            }
            printf("\n");
        } else if (choice != 0) {
            printf("Неверный выбор.\n");
        }
    } while (choice != 0);

    return 0;
}

int r10(int tmax) {
    if (tmax <= 0) {
        return 0;
    }
    return 1 + rand() % tmax;
}

double rdbl(double dmin, double dmax) {
    double r = (double)rand() / ((double)RAND_MAX + 1.0);
    return dmin + r * (dmax - dmin);
}

void r10m(int *arr, int n, int tmax) {
    if (arr == 0 || n <= 0 || tmax <= 0) {
        return;
    }
    for (int i = 0; i < n; i++) {
        arr[i] = r10(tmax);
    }
}

void rdblm(double *arr, int n, double dm) {
    if (arr == 0 || n <= 0) {
        return;
    }
    for (int i = 0; i < n; i++) {
        arr[i] = rdbl(-dm, dm);
    }
}

int *sort33(int *start, int *end, int k) {
    if (start == 0 || end == 0 || start >= end || k <= 0) {
        return 0;
    }

    int len = (int)(end - start);
    int idx_list[100];
    int count = 0;

    /* k-кратные позиции (1..len) -> индексы pos - 1 */
    for (int pos = k; pos <= len; pos += k) {
        idx_list[count] = pos - 1;
        count++;
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            int a_idx = idx_list[j];
            int b_idx = idx_list[j + 1];
            double abs_a = fabs((double)start[a_idx]);
            double abs_b = fabs((double)start[b_idx]);
            if (abs_a < abs_b) {
                int tmp = start[a_idx];
                start[a_idx] = start[b_idx];
                start[b_idx] = tmp;
            }
        }
    }

    return start;
}