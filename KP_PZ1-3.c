/*
* Автор: Бакатанова Алла Вячеславовна бИД-261
* Основы программирования и алгоритмизация
* Тема КП:"Разработка программы анализа функций"
* Вариант 1
* Программа считает значения двух функций Y и V
*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define N_START 10 /* начальный размер динамических массивов */
#define WIDTH 60 /* ширина графика в символах */
#define EPS 1e-9 /* допуск при сравнении дробных чисел */

/* тип указателя на функцию: принимает x, a, b и возвращает значение функции */
typedef double (*TFun)(double x, double a, double b);

/* прототипы функций */
double func_y(double x, double a, double b);
double func_v(double x, double a, double b);
int func_odz(double x, int fn);
int func_count(double xn, double xk, double h, int type);
double *func_grid(double *px, int n, double xn, double h, int type);
int *func_odz_mas(double *px, int *pok, int n, int fn);
double *func_values(TFun f, double a, double b, double *px, int *pok, double *pres, int n);
int func_count_ok(int *pok, int n, int start, int step);
double func_min(double *pres, int *pok, int n);
double func_max(double *pres, int *pok, int n);
int func_col(double y, double ymin, double ymax);
double func_rand(double xmin, double xmax);
double func_prod(double *pres, int *pok, int n);

/* главная функция, выводит меню, вводит данные и выводит результаты */
int main(void) {
	double a, b;                       /* параметры функции Y */
	double x, res;                     /* аргумент и результат для пунктов 1-2 */
	double xn, xk, h;                  /* начало, конец интервала и шаг */
	int type;                          /* вид интервала 1-4 */
	double *mas_x;                     /* динамический массив иксов таблицы */
	double *mas_res;                   /* динамический массив значений функции */
	int *mas_ok;                       /* динамический массив: 1 - в ОДЗ, 0 - вне ОДЗ */
	int n = 0;                         /* число точек в последней построенной таблице */
	int cnt;                           /* введённое количество x (пункты 6, 8) */
	int show;                          /* 1 - после пункта меню напечатать таблицу */
	int choice;                        /* выбранный пункт меню */
	int i;
	double ymin, ymax;                 /* наименьшее и наибольшее значение графика */
	int fn;                            /* какую фун-ю считать: 1 - Y, 2 - V */
	TFun f;                            /* указатель на выбранную функцию: func_y или func_v */
	int col, j;                        /* номер столбца звёздочки и счётчик для пробелов */
	int k;                             /* число точек в одз */
	double prod;                       /* произведение для пункта 9*/

	setlocale(LC_ALL, "RUS");
	setlocale(LC_NUMERIC, "C");
	srand(time(NULL));

	/* выделение памяти под массивы: malloc - без обнуления, calloc - с обнулением */
	mas_x = (double *)malloc(N_START * sizeof(double));
	mas_res = (double *)calloc(N_START, sizeof(double));
	mas_ok = (int *)calloc(N_START, sizeof(int));
	if (mas_x == NULL || mas_res == NULL || mas_ok == NULL) {
		printf("Ошибка выделения памяти\n");
		return 1;
	}

	printf(" ******************************************************\n");
	printf(" *                                                    *\n");
	printf(" *        Курсовой проект по дисциплине ОПиА          *\n");
	printf(" *                                                    *\n");
	printf(" * Тема: Разработка программы анализа функций         *\n");
	printf(" *                                                    *\n");
	printf(" * Выполнила: Бакатанова А.В., бИД-261                *\n");
	printf(" * Вариант 1                                          *\n");
	printf(" *                                                    *\n");
	printf(" * Задание:                                           *\n");
	printf(" *                                                    *\n");
	printf(" * Y(x) = (a - e^(bx)) / ln|2x|                       *\n");
	printf(" *                                                    *\n");
	printf(" *        | 1 + sqrt|cos x|, если x > 1               *\n");
	printf(" * V(x) = | x + 1, если -0.5 <= x <= 1                *\n");
	printf(" *        | 1 - x^2, если x < -0.5                    *\n");
	printf(" *                                                    *\n");
	printf(" ******************************************************\n\n");
	printf("Указывать дробные числа через точку, например: 0.5 \n");
	printf("Введите два параметра a и b функции Y: ");
	scanf("%lf %lf", &a, &b);
	do {
		printf("\nМЕНЮ\n");
		printf("1. Значение Y(x)\n");
		printf("2. Значение V(x)\n");
		printf("3. Таблица Y(x)\n");
		printf("4. Таблица V(x)\n");
		printf("5. График\n");
		printf("6. Набор значений x\n");
		printf("7. 10 значений с шагом\n");
		printf("8. Случайные x\n");
		printf("9. Произведение значений с чётными номерами\n");
		printf("10. Выход\n");
		printf("Ваш выбор: ");
		scanf("%d", &choice);
		show = 0;
		switch (choice) {
		case 1:                        /* Y в точке */
			printf("Введите x: ");
			scanf("%lf", &x);
			if (func_odz(x, 1) == 1) {
				res = func_y(x, a, b);
				printf("Y(%.4lf) = %.4lf\n", x, res);
			} else {
				printf("x = %.4lf не входит в ОДЗ\n", x);
			}
			break;
		case 2:                        /* V в точке */
			printf("Введите x: ");
			scanf("%lf", &x);
			res = func_v(x, a, b);
			printf("V(%.4lf) = %.4lf\n", x, res);
			break;
		case 3:                        /* таблица Y */
			fn = 1;
			f = func_y;
			printf("Введите xn, xk и шаг h: ");
			scanf("%lf %lf %lf", &xn, &xk, &h);
			printf("Вид интервала: 1 - (xn, xk), 2 - [xn, xk), ");
			printf("3 - (xn, xk], 4 - [xn, xk]: ");
			scanf("%d", &type);
			n = func_count(xn, xk, h, type);
			if (n > 0) {
				/* realloc - меняем размер массивов под новое число точек */
				mas_x = (double *)realloc(mas_x, n * sizeof(double));
				mas_res = (double *)realloc(mas_res, n * sizeof(double));
				mas_ok = (int *)realloc(mas_ok, n * sizeof(int));
				mas_x = func_grid(mas_x, n, xn, h, type);
				mas_ok = func_odz_mas(mas_x, mas_ok, n, fn);
				mas_res = func_values(f, a, b, mas_x, mas_ok, mas_res, n);
			}
			show = 1;                  /* таблицу напечатает общий цикл после switch */
			break;
		case 4:                        /* таблица V */
			fn = 2;
			f = func_v;
			printf("Введите xn, xk и шаг h: ");
			scanf("%lf %lf %lf", &xn, &xk, &h);
			printf("Вид интервала: 1 - (xn, xk), 2 - [xn, xk),");
			printf(" 3 - (xn, xk], 4 - [xn, xk]: ");
			scanf("%d", &type);
			n = func_count(xn, xk, h, type);
			if (n > 0) {
				/* realloc - меняем размер массивов под новое число точек */
				mas_x = (double *)realloc(mas_x, n * sizeof(double));
				mas_res = (double *)realloc(mas_res, n * sizeof(double));
				mas_ok = (int *)realloc(mas_ok, n * sizeof(int));
				mas_x = func_grid(mas_x, n, xn, h, type);
				mas_ok = func_odz_mas(mas_x, mas_ok, n, fn);
				mas_res = func_values(f, a, b, mas_x, mas_ok, mas_res, n);
			}
			show = 1;
			break;
		case 5:                        /* график */
			printf("Какую функцию рисовать?\n");
			printf("1. Y\n");
			printf("2. V\n");
			printf("Ваш выбор: ");
			scanf("%d", &fn);
			if (fn == 1)
				f = func_y;
			else
				f = func_v;
			printf("Введите xn, xk и шаг h: ");
			scanf("%lf %lf %lf", &xn, &xk, &h);
			n = func_count(xn, xk, h, 4);
			if (n > 0) {
				mas_x = (double *)realloc(mas_x, n * sizeof(double));
				mas_res = (double *)realloc(mas_res, n * sizeof(double));
				mas_ok = (int *)realloc(mas_ok, n * sizeof(int));
				mas_x = func_grid(mas_x, n, xn, h, 4);
				mas_ok = func_odz_mas(mas_x, mas_ok, n, fn);
				mas_res = func_values(f, a, b, mas_x, mas_ok, mas_res, n);
			}
			k = func_count_ok(mas_ok, n, 0, 1);
			if (k == 0) {
				printf("Нет точек для графика\n");
			} else {
				ymin = func_min(mas_res, mas_ok, n);
				ymax = func_max(mas_res, mas_ok, n);
				/* масштаб: левый край строки - ymin, правый - ymax */
				printf("Ось значений: слева ymin = %.4lf, справа ymax = %.4lf\n",
					ymin, ymax);
				printf("    x    |   f(x)    | ymin -> ymax\n");
				for (i = 0; i < n; i++) {
					printf("%8.3lf |", mas_x[i]);
					if (mas_ok[i] == 0) {
						printf(" вне ОДЗ\n");
						continue;
					}
					printf("%10.4lf |", mas_res[i]);
					col = func_col(mas_res[i], ymin, ymax);
					for (j = 0; j < col; j++)
						printf(" ");
					printf("*\n");
				}
			}
			break;
		case 6:                        /* набор значений x */
			printf("Какую функцию считать?\n");
			printf("1. Y\n");
			printf("2. V\n");
			printf("Ваш выбор: ");
			scanf("%d", &fn);
			if (fn == 1)
				f = func_y;
			else
				f = func_v;
			printf("Сколько будет x? ");
			scanf("%d", &cnt);         /* количество читаем в cnt, а не в n */
			if (cnt < 1) {
				printf("Неверное количество\n");
				break;
			}
			mas_x = (double *)realloc(mas_x, cnt * sizeof(double));
			mas_res = (double *)realloc(mas_res, cnt * sizeof(double));
			mas_ok = (int *)realloc(mas_ok, cnt * sizeof(int));
			for (i = 0; i < cnt; i++) {
				printf("x%d = ", i + 1);
				scanf("%lf", &mas_x[i]);
			}
			mas_ok = func_odz_mas(mas_x, mas_ok, cnt, fn);
			mas_res = func_values(f, a, b, mas_x, mas_ok, mas_res, cnt);
			n = cnt;                   /* массив заполнен - запоминаем размер */
			show = 1;
			break;
		case 7:                        /* 10 значений с шагом */
			printf("Какую функцию считать?\n");
			printf("1. Y\n");
			printf("2. V\n");
			printf("Ваш выбор: ");
			scanf("%d", &fn);
			if (fn == 1)
				f = func_y;
			else
				f = func_v;
			printf("Введите начало xn и шаг h: ");
			scanf("%lf %lf", &xn, &h);
			xk = xn + 9 * h;           /* 10 точек: xn и ещё 9 шагов */
			n = func_count(xn, xk, h, 4);
			if (n > 0) {
				mas_x = (double *)realloc(mas_x, n * sizeof(double));
				mas_res = (double *)realloc(mas_res, n * sizeof(double));
				mas_ok = (int *)realloc(mas_ok, n * sizeof(int));
				mas_x = func_grid(mas_x, n, xn, h, 4);
				mas_ok = func_odz_mas(mas_x, mas_ok, n, fn);
				mas_res = func_values(f, a, b, mas_x, mas_ok, mas_res, n);
			}
			show = 1;
			break;
		case 8:                         /* случайные иксы */
			printf("Какую функцию считать?\n");
			printf("1. Y\n");
			printf("2. V\n");
			printf("Ваш выбор: ");
			scanf("%d", &fn);
			if (fn == 1)
				f = func_y;
			else
				f = func_v;
			printf("Сколько будет x? ");
			scanf("%d", &cnt);
			if (cnt < 1) {
				printf("Неверное количество\n");
				break;
			}
			printf("Введите xmin и xmax: ");
			scanf("%lf %lf", &xn, &xk);
			if (xn >= xk) {            /* границы перепутаны или равны */
				printf("Неверные границы: xmin должен быть меньше xmax\n");
				break;
			}
			mas_x = (double *)realloc(mas_x, cnt * sizeof(double));
			mas_res = (double *)realloc(mas_res, cnt * sizeof(double));
			mas_ok = (int *)realloc(mas_ok, cnt * sizeof(int));
			for (i = 0; i < cnt; i++) {
				mas_x[i] = func_rand(xn, xk);
			}
			mas_ok = func_odz_mas(mas_x, mas_ok, cnt, fn);
			mas_res = func_values(f, a, b, mas_x, mas_ok, mas_res, cnt);
			n = cnt;
			show = 1;
			break;
		case 9:                         /* произведение значений с чётными номерами */
			printf("Перемножаются значения с номерами 2, 4, 6...\n");
			k = func_count_ok(mas_ok, n, 1, 2);
			if (k == 0) {
				printf("Нет значений: сначала постройте таблицу (п. 3, 4, 6, 7, 8)\n");
			} else {
				prod = func_prod(mas_res, mas_ok, n);
				printf("Произведение = %.4lf, количество значений: %d\n", prod, k);
			}
			break;
		case 10:                        /* выход */
			printf("Работа завершена\n");
			break;
		default:
			printf("Нет такого пункта\n");
			break;
		}
		/* общий вывод таблицы для пунктов 3, 4, 6, 7, 8 */
		if (show == 1) {
			if (n == 0) {
				printf("Нет точек: проверьте интервал и шаг\n");
			} else {
				printf(" |    x     |    f(x)     | \n");
				for (i = 0; i < n; i++) {
					if (mas_ok[i] == 1)
						printf(" | %8.3lf | %11.4lf | \n", mas_x[i], mas_res[i]);
					else
						printf(" | %8.3lf | %11s | \n", mas_x[i], "вне ОДЗ");
				}
			}
		}
	} while (choice != 10);
	/* освобождение памяти */
	free(mas_x);
	free(mas_res);
	free(mas_ok);
	return 0;
}

/*
 * вычисляет Y(x) по формуле заданной для варианта
 * x, a, b - аргумент и параметры
 * вызывается только для x из ОДЗ (проверка - func_odz)
 * возвращает значение Y(x)
 */
double func_y(double x, double a, double b) {
	return (a - exp(b * x)) / log(fabs(2 * x));
}

/*
 * вычисляет кусочную функцию V(x):
 *   1 + sqrt|cos x|, если x > 1
 *   x + 1,           если -0.5 <= x <= 1
 *   1 - x^2,         если x < -0.5
 * x - аргумент; a, b не используются, нужны для совпадения с типом TFun
 * возвращает значение V(x)
 */
double func_v(double x, double a, double b) {
	if (x > 1) {
		return 1 + sqrt(fabs(cos(x)));
	} else if (x >= -0.5 && x <= 1) {
		return x + 1;
	} else {
		return 1 - x * x;
	}
}

/*
 * проверяет, входит ли x в ОДЗ функции
 * fn - номер функции: 1 - Y, 2 - V
 * у Y: x != 0 и |x| != 0.5 (сравнение с допуском EPS); V определена везде
 * возвращает 1, если x входит в ОДЗ; 0, если нет
 */
int func_odz(double x, int fn) {
	if (fn == 1 && (fabs(x) < EPS || fabs(fabs(x) - 0.5) < EPS))
		return 0;
	return 1;
}

/*
 * считает, сколько точек будет в таблице на интервале от xn до xk с шагом h
 * type - вид интервала: 1 (xn,xk), 2 [xn,xk), 3 (xn,xk], 4 [xn,xk]
 * каждый x проверяется на попадание в интервал с допуском EPS
 * возвращает число точек; 0 - неверный шаг, вид интервала или точек нет
 */
int func_count(double xn, double xk, double h, int type) {
	int n = 0; /* число точек */
	double x0; /* первый x таблицы */
	double x; /* текущий аргумент */
	if (h <= 0 || type < 1 || type > 4)
		return 0;
	x0 = xn;
	if (type == 1 || type == 3)    /* левая граница не входит */
		x0 = xn + h;
	x = x0;
	/* виды 3, 4: x <= xk (xk входит); виды 1, 2: x < xk (xk не входит) */
	while ((type >= 3 && x <= xk + EPS) || (type <= 2 && x < xk - EPS)) {
		n++;
		x = x0 + n * h;
	}
	return n;
}

/*
 * заполняет массив иксов таблицы: x = x0 + i*h
 * px - указатель на массив, n - число точек
 * xn, h, type - начало, шаг и вид интервала (для видов 1, 3 начинаем с xn + h)
 * возвращает указатель на заполненный массив
 */
double *func_grid(double *px, int n, double xn, double h, int type) {
	int i;
	double x0 = xn; /* первый x таблицы */
	if (type == 1 || type == 3)
		x0 = xn + h;
	for (i = 0; i < n; i++) {
		px[i] = x0 + i * h;
	}
	return px;
}

/*
 * заполняет массив признаков ОДЗ для массива иксов
 * px - массив иксов, pok - массив признаков, n - их количество
 * fn - номер функции: 1 - Y, 2 - V
 * возвращает указатель на заполненный массив признаков
 */
int *func_odz_mas(double *px, int *pok, int n, int fn) {
	int i;
	for (i = 0; i < n; i++) {
		pok[i] = func_odz(px[i], fn);
	}
	return pok;
}

/*
 * считает функцию f для каждого x из массива
 * px - массив иксов, pok - массив признаков ОДЗ, n - их количество
 * pres - массив для значений; для точек вне ОДЗ записывается 0
 * возвращает указатель на заполненный массив значений
 */
double *func_values(TFun f, double a, double b, double *px, int *pok, double *pres, int n) {
	int i;
	for (i = 0; i < n; i++) {
		if (pok[i] == 1)
			pres[i] = f(px[i], a, b);
		else
			pres[i] = 0;
	}
	return pres;
}

/*
 * считает точки, входящие в ОДЗ, начиная с индекса start с шагом step
 * start = 0, step = 1 - все точки (для графика)
 * start = 1, step = 2 - точки с чётными номерами 2, 4, 6... (для произведения)
 * возвращает число таких точек
 */
int func_count_ok(int *pok, int n, int start, int step) {
	int k = 0;
	int i;
	for (i = start; i < n; i += step) {
		if (pok[i] == 1)
			k++;
	}
	return k;
}

/*
 * ищет наименьшее значение функции в таблице, точки вне ОДЗ пропускает
 * вызывается, только если в ОДЗ есть хотя бы одна точка
 * возвращает минимум
 */
double func_min(double *pres, int *pok, int n) {
	int i;
	int first = 1;   /* 1 - ещё не было ни одной точки в ОДЗ */
	double min = 0;
	for (i = 0; i < n; i++) {
		if (pok[i] == 0)
			continue;
		if (first == 1 || pres[i] < min) {
			min = pres[i];
			first = 0;
		}
	}
	return min;
}

/*
 * ищет наибольшее значение функции в таблице, точки вне ОДЗ пропускает
 * вызывается, только если в ОДЗ есть хотя бы одна точка
 * возвращает максимум
 */
double func_max(double *pres, int *pok, int n) {
	int i;
	int first = 1;   /* 1 - ещё не было ни одной точки в ОДЗ */
	double max = 0;
	for (i = 0; i < n; i++) {
		if (pok[i] == 0)
			continue;
		if (first == 1 || pres[i] > max) {
			max = pres[i];
			first = 0;
		}
	}
	return max;
}

/*
 * переводит значение функции в номер столбца для графика
 * y - значение, ymin и ymax - границы значений на графике
 * возвращает номер столбца от 0 до WIDTH - 1
 */
int func_col(double y, double ymin, double ymax) {
	if (ymax == ymin)
		return 0;
	return (int)((y - ymin) / (ymax - ymin) * (WIDTH - 1));
}

/*
 * возвращает случайное число на интервале от xmin до xmax
 */
double func_rand(double xmin, double xmax) {
	return xmin + (xmax - xmin) * rand() / RAND_MAX;
}

/*
 * перемножает значения функции с чётными номерами (2, 4, 6...)
 * номера считаются с 1, в масиве это индексы 1, 3, 5...
 * пропускает точки вне ОДЗ
 * возвращает произведение
 */
double func_prod(double *pres, int *pok, int n) {
	int i;
	double prod = 1;
	for (i = 1; i < n; i += 2) {
		if (pok[i] == 1)
			prod = prod * pres[i];
	}
	return prod;
}
