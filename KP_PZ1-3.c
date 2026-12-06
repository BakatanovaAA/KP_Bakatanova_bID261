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

#define N_MAX 100 /* мак число строк в таблице */
#define WIDTH 60 /* ширина графика в символах */

/* тип указателя на функцию */
typedef int (*TFun)(double x, double a, double b, double *py);

/* прототипы функций */
int func_y(double x, double a, double b, double *py);
int func_v(double x, double a, double b, double *pv);
int func_tabl(TFun f, double xn, double xk, double h, int type,
	double a, double b, double *px, double *pres, int *pok);
int func_minmax(double *pres, int *pok, int n, double *pmin, double *pmax);
int func_col(double y, double ymin, double ymax);
void func_set(TFun f, double a, double b, double *px, int n, double *pres, int *pok);
double func_rand(double xmin, double xmax);
int func_prod(double *pres, int *pok, int n, double *pprod);

/* главная функция, выводит меню, вводит данные и выводит результаты */
int main(void) {
	double a, b;                       /* параметры функции Y */
	double x, res;                     /* аргумент и результат для пунктов 1-2 */
	double xn, xk, h;                  /* начало, конец интервала и шаг */
	int type;                          /* вид интервала 1-4 */
	double mas_x[N_MAX];               /* иксы таблицы */
	double mas_res[N_MAX];             /* значения функции */
	int mas_ok[N_MAX];                 /* 1 - посчитано, 0 - вне ОДЗ */
	int n = 0;                         /* число точек в таблице */
	int choice;                        /* выбранный пункт меню */
	int i;
	double ymin, ymax;                 /* наименьшее и наибольшее значение графика */
	int fn;                            /* какую фун-ю рисовать */
	int col, j;                        /* номер столбца звёздочки и счётчик для пробелов */
	int k;                             /* число точек в одз */
	double prod;                       /* произведение для пункта 9*/



	setlocale(LC_ALL, "RUS");
	setlocale(LC_NUMERIC, "C");
	srand(time(NULL));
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
	printf("Дробные числа вводите через точку, например: 0.5 \n");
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
		switch (choice) {
		case 1:                        /* Y в точке */
			printf("Введите x: ");
			scanf("%lf", &x);
			if (func_y(x, a, b, &res) == 1) {
				printf("Y(%.4lf) = %.4lf\n", x, res);
			} else {
				printf("x = %.4lf не входит в ОДЗ\n", x);
			}
			break;
		case 2:                        /* V в точке */
			printf("Введите x: ");
			scanf("%lf", &x);
			func_v(x, a, b, &res);
			printf("V(%.4lf) = %.4lf\n", x, res);
			break;
		case 3:                        /* таблица Y */
			printf("Введите xn, xk и шаг h: ");
			scanf(" %lf %lf %lf", &xn, &xk, &h);
			printf("Вид интервала: 1 - (xn, xk), 2 - [xn, xk), ");
			printf("3 - (xn, xk], 4 - [xn, xk]: ");
			scanf("%d", &type);
			n = func_tabl(func_y, xn, xk, h, type, a, b,
				mas_x, mas_res, mas_ok);
			if (n == 0) {
				printf("Нет точек: проверьте интервал и шаг\n");
			} else {
				printf(" |    x     |    Y(x)   | \n");
				for (i = 0; i < n; i++) {
					if (mas_ok[i] == 1)
						printf(" | %8.3lf | %11.4lf | \n", mas_x[i], mas_res[i]);
					else
						printf(" | %8.3lf | %11s | \n", mas_x[i], "вне ОДЗ");
				}
			}
			break;
		case 4:                        /* таблица V */
			printf("Введите xn, xk и шаг h: ");
			scanf(" %lf %lf %lf", &xn, &xk, &h);
			printf("Вид интервала: 1 - (xn, xk), 2 - [xn, xk),");
			printf(" 3 - (xn, xk], 4 - [xn, xk]: ");
			scanf("%d", &type);
			n = func_tabl(func_v, xn, xk, h, type, a, b,
				mas_x, mas_res, mas_ok);
			if (n == 0) {
				printf("Нет точек: проверьте интервал и шаг\n");
			} else {
				printf(" |    x     |      V(x)   | \n");
				for (i = 0; i < n; i++)
					printf(" | %8.3lf | %11.4lf | \n", mas_x[i], mas_res[i]);
			}
			break;
		case 5:                        /* график */
			printf("Какую функцию рисовать?\n");
			printf("1. Y\n");
			printf("2. V\n");
			printf("Ваш выбор: ");
			scanf("%d", &fn);
			printf("Введите xn, xk и шаг h: ");
			scanf(" %lf %lf %lf", &xn, &xk, &h);
			if (fn == 1)
				n = func_tabl(func_y, xn, xk, h, 4, a, b,
					mas_x, mas_res, mas_ok);
			else 
				n = func_tabl(func_v, xn, xk, h, 4, a, b,
				mas_x, mas_res, mas_ok);
			k = func_minmax(mas_res, mas_ok, n, &ymin, &ymax);
			if (k == 0) {
				printf("Нет точек для графика\n");
			} else {
				for (i = 0; i < n; i++) {
					printf("%8.3lf |", mas_x[i]);
					if (mas_ok[i] == 0) {
						printf("вне ОДЗ\n");
						continue;
					}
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
			printf("Сколько будет x? ");
			scanf("%d", &n);
			if (n < 1 || n > N_MAX) {
				printf("Неверное количество\n");
			} else {
				for (i = 0; i < n; i++) {
					printf("x%d = ", i + 1);
					scanf("%lf", &mas_x[i]);
				}
				if (fn == 1)
					func_set(func_y, a, b, mas_x, n, mas_res, mas_ok);
				else 
					func_set(func_v, a, b, mas_x, n, mas_res, mas_ok);
				printf(" |    x     |    f(x)   | \n");
				for (i = 0; i < n; i++) {
					if (mas_ok[i] == 1)
						printf(" | %8.3lf | %11.4lf | \n", mas_x[i], mas_res[i]);
					else
						printf(" | %8.3lf | %11s | \n", mas_x[i], "вне ОДЗ");
				}
			}
			break;
		case 7:                        /* 10 значений с шагом */
			printf("Какую функцию считать?\n");
			printf("1. Y\n");
			printf("2. V\n");
			printf("Ваш выбор: ");
			scanf("%d", &fn);
			printf("Введите начало xn и шаг h: ");
			scanf("%lf %lf", &xn, &h);
			xk = xn + 9 * h;
			if (fn == 1)
				n = func_tabl(func_y, xn, xk, h, 4, a, b,
					mas_x, mas_res, mas_ok);
			else
				n = func_tabl(func_v, xn, xk, h, 4, a, b,
					mas_x, mas_res, mas_ok);
			if (n == 0) {
				printf("Неверный шаг\n");
			} else {
				printf(" |    x     |    f(x)   | \n");
				for (i = 0; i < n; i++) {
					if (mas_ok[i] == 1)
						printf(" | %8.3lf | %11.4lf | \n", mas_x[i], mas_res[i]);
					else
						printf(" | %8.3lf | %11s | \n", mas_x[i], "вне ОДЗ");
				}
			}
			break;
		case 8:                         /* случайные иксы */
			printf("Какую функцию считать?\n");
			printf("1. Y\n");
			printf("2. V\n");
			printf("Ваш выбор: ");
			scanf("%d", &fn);
			printf("Сколько будет x? ");
			scanf("%d", &n);
			if (n < 1 || n > N_MAX) {
				printf("Неверное количество\n");
			} else {
				printf("Введите xmin и xmax: ");
				scanf("%lf %lf", &xn, &xk);
				for (i = 0; i < n; i++) {
					mas_x[i] = func_rand(xn, xk);
				}
				if (fn == 1)
					func_set(func_y, a, b, mas_x, n, mas_res, mas_ok);
				else
					func_set(func_v, a, b, mas_x, n, mas_res, mas_ok);
				printf(" |    x     |    f(x)   | \n");
				for (i = 0; i < n; i++) {
					if (mas_ok[i] == 1)
						printf(" | %8.3lf | %11.4lf | \n", mas_x[i], mas_res[i]);
					else
						printf(" | %8.3lf | %11s | \n", mas_x[i], "вне ОДЗ");
				}
			}
				break;
		case 9:                         /* произведение значений с чётными номерами */
			printf("Перемножаются значения с номерами 2, 4, 6...\n");
			k = func_prod(mas_res, mas_ok, n, &prod);
			if (k == 0)
				printf("Нет значений: сначала постройте таблицу (п. 3, 4, 6, 7, 8)\n");
			else
				printf("Произведение = %.4lf, количество значений: %d\n", prod, k);
			break;
		case 10:                        /* выход */
			printf("Работа завершена\n");
			break;
		default:
			printf("Нет такого пункта\n");
			break;
		}
	} while (choice != 10);
	return 0;
}
/* вычисляет Y(x) по формуле заданной для варианта
* x, a, b - аргумент и параметры
* py - это адрес для полученного результата
* возвращает 1, если х входит в ОДЗ; 0, если нет
*/

int func_y(double x, double a, double b, double *py) {
	if (x == 0 || fabs(x) == 0.5)
		return 0;
	else {
		*py = (a - exp(b*x)) / log(fabs(2*x));
		return 1;
	}
}

/*
 * вычисляет кусочную функцию V(x):
 *   1 + sqrt|cos x|, если x > 1
 *   x + 1,           если -0.5 <= x <= 1
 *   1 - x^2,         если x < -0.5
 * x - аргумент, pv - адрес для результата
 * a, b не используются, нужны для совпадения с типом TFun
 * возвращает 1: V определена при любом x
 */
int func_v(double x, double a, double b, double *pv) {
	if (x > 1) {
		*pv = 1 + sqrt(fabs(cos(x)));
	}
	else if (x >= -0.5 && x <= 1) {
		*pv = x + 1;
	}
	else {
		*pv = 1 - x * x;
	}
	return 1;

}

/*
 * заполняет таблицу значений функции f на интервале от xn до xk с шагом h
 * type - вид интервала: 1 (xn,xk), 2 [xn,xk), 3 (xn,xk], 4 [xn,xk]
 * a, b - параметры функции; 
 * px, pres, pok - массивы иксов, значений и признаков ОДЗ
 * возвращает количество посчитанных точек
 */
int func_tabl(TFun f, double xn, double xk, double h, int type,
	double a, double b, double *px, double *pres, int *pok) {
	int n = 0; /* число посчитанных точек */
	double x; /* текущий аргумент */
	double x_end; /* граница, до которой идёт цикл */
	if (h <= 0 || type < 1 || type > 4)
		return 0;
	x = xn;
	if (type == 1 || type == 3)
		x = xn + h;
	if (type == 3 || type == 4)
		x_end = xk + h / 2;
	else
		x_end = xk - h / 2;
	while (x < x_end && n < N_MAX) {
		px[n] = x;
		pok[n] = f(x, a, b, &pres[n]);
		n++;
		x = x + h;
	}
	return n;
}

/*
 * ищет наименьшее и наибольшее значение функции в таблице
 * pres, pok - массивы значений и признаков ОДЗ, n - число точек
 * pmin, pmax - адреса для минимума и максимума
 * возвращает число точек, входящих в ОДЗ
 */
int func_minmax(double *pres, int *pok, int n, double *pmin, double *pmax) {
	int k = 0; /* хорошие точки */
	int i = 0; /* счётчик для цикла */
	for (i = 0; i < n; i++) {
		if (pok[i] == 0)
			continue;
		if (k == 0) {
			*pmin = pres[i];
			*pmax = pres[i];
		} else {
			if (pres[i] < *pmin)
				*pmin = pres[i];
			if (pres[i] > *pmax)
				*pmax = pres[i];
		}
		k++;
	}
	return k;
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
 * считает функцию f для каждого x из готового набора
 * px - массив иксов, n - их количество
 * pres, pok - массивы для значений и признаков ОДЗ
 */
void func_set(TFun f, double a, double b, double *px, int n, double *pres, int *pok) {
	int i;
	for (i = 0; i < n; i++) {
		pok[i] = f(px[i], a, b, &pres[i]);
	}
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
 * pprod - адрес для произведения
 * возвращает число перемноженных элементов
 */
int func_prod(double *pres, int *pok, int n, double *pprod) {
	int k = 0;
	int i;
	*pprod = 1;
	for (i = 1; i < n; i += 2) {
		if (pok[i] == 0)
			continue;
		else 
			*pprod = *pprod * pres[i];
		k++;
	}
	return k;
}