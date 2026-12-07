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
#define EPS 1e-9 /* допуск при сравнении дробных чисел */

/* тип указателя на функцию: возвращает значение, через pok - признак ОДЗ */
typedef double (*TFun)(double x, double a, double b, int *pok);

/* прототипы функций */
double func_y(double x, double a, double b, int *pok);
double func_v(double x, double a, double b, int *pok);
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
	int ok;                            /* признак ОДЗ для пунктов 1-2: 1 - посчитано, 0 - вне ОДЗ */
	double xn, xk, h;                  /* начало, конец интервала и шаг */
	int type;                          /* вид интервала 1-4 */
	double mas_x[N_MAX];               /* иксы таблицы */
	double mas_res[N_MAX];             /* значения функции */
	int mas_ok[N_MAX];                 /* 1 - посчитано, 0 - вне ОДЗ */
	int n = 0;                         /* число точек в последней построенной таблице */
	int cnt;                           /* введённое количество x (пункты 6, 8) */
	int show;                          /* 1 - после пункта меню напечатать таблицу */
	int choice;                        /* выбранный пункт меню */
	int i;
	double ymin, ymax;                 /* наименьшее и наибольшее значение графика */
	int fn;                            /* какую фун-ю считать: 1 - Y, 2 - V */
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
	/* scanf возвращает число прочитанных значений: пока не прочитаны оба, просим ещё раз */
	while (scanf("%lf %lf", &a, &b) != 2) {
		while (getchar() != '\n');     /* очищаем неверный ввод */
		printf("Ошибка ввода, введите два числа: ");
	}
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
		if (scanf("%d", &choice) != 1) {
			while (getchar() != '\n');
			choice = 0;                /* такого пункта нет - сработает default */
		}
		show = 0;
		switch (choice) {
		case 1:                        /* Y в точке */
			printf("Введите x: ");
			if (scanf("%lf", &x) != 1) {
				while (getchar() != '\n');
				printf("Ошибка ввода\n");
				break;
			}
			res = func_y(x, a, b, &ok);
			if (ok == 1) {
				printf("Y(%.4lf) = %.4lf\n", x, res);
			}
			else {
				printf("x = %.4lf не входит в ОДЗ\n", x);
			}
			break;
		case 2:                        /* V в точке */
			printf("Введите x: ");
			if (scanf("%lf", &x) != 1) {
				while (getchar() != '\n');
				printf("Ошибка ввода\n");
				break;
			}
			res = func_v(x, a, b, &ok); /* V определена везде, ok всегда 1 */
			printf("V(%.4lf) = %.4lf\n", x, res);
			break;
		case 3:                        /* таблица Y */
			printf("Введите xn, xk и шаг h: ");
			if (scanf("%lf %lf %lf", &xn, &xk, &h) != 3) {
				while (getchar() != '\n');
				printf("Ошибка ввода\n");
				break;
			}
			printf("Вид интервала: 1 - (xn, xk), 2 - [xn, xk), ");
			printf("3 - (xn, xk], 4 - [xn, xk]: ");
			if (scanf("%d", &type) != 1) {
				while (getchar() != '\n');
				printf("Ошибка ввода\n");
				break;
			}
			n = func_tabl(func_y, xn, xk, h, type, a, b,
				mas_x, mas_res, mas_ok);
			show = 1;                  /* таблицу напечатает общий цикл после switch */
			break;
		case 4:                        /* таблица V */
			printf("Введите xn, xk и шаг h: ");
			if (scanf("%lf %lf %lf", &xn, &xk, &h) != 3) {
				while (getchar() != '\n');
				printf("Ошибка ввода\n");
				break;
			}
			printf("Вид интервала: 1 - (xn, xk), 2 - [xn, xk),");
			printf(" 3 - (xn, xk], 4 - [xn, xk]: ");
			if (scanf("%d", &type) != 1) {
				while (getchar() != '\n');
				printf("Ошибка ввода\n");
				break;
			}
			n = func_tabl(func_v, xn, xk, h, type, a, b,
				mas_x, mas_res, mas_ok);
			show = 1;
			break;
		case 5:                        /* график */
			printf("Какую функцию рисовать?\n");
			printf("1. Y\n");
			printf("2. V\n");
			printf("Ваш выбор: ");
			if (scanf("%d", &fn) != 1 || (fn != 1 && fn != 2)) {
				while (getchar() != '\n');
				printf("Ошибка ввода\n");
				break;
			}
			printf("Введите xn, xk и шаг h: ");
			if (scanf("%lf %lf %lf", &xn, &xk, &h) != 3) {
				while (getchar() != '\n');
				printf("Ошибка ввода\n");
				break;
			}
			if (fn == 1)
				n = func_tabl(func_y, xn, xk, h, 4, a, b,
					mas_x, mas_res, mas_ok);
			else
				n = func_tabl(func_v, xn, xk, h, 4, a, b,
					mas_x, mas_res, mas_ok);
			if (n == -1) {             /* точек больше, чем помещается в массив */
				printf("Точек больше %d, увеличьте шаг\n", N_MAX);
				n = 0;
				break;
			}
			k = func_minmax(mas_res, mas_ok, n, &ymin, &ymax);
			if (k == 0) {
				printf("Нет точек для графика\n");
			}
			else {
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
			if (scanf("%d", &fn) != 1 || (fn != 1 && fn != 2)) {
				while (getchar() != '\n');
				printf("Ошибка ввода\n");
				break;
			}
			printf("Сколько будет x? ");
			/* количество читаем в cnt, а не в n: при ошибке n не испортится */
			if (scanf("%d", &cnt) != 1 || cnt < 1 || cnt > N_MAX) {
				while (getchar() != '\n');
				printf("Неверное количество (от 1 до %d)\n", N_MAX);
				break;
			}
			for (i = 0; i < cnt; i++) {
				printf("x%d = ", i + 1);
				if (scanf("%lf", &mas_x[i]) != 1) {
					while (getchar() != '\n');
					break;             /* выходим из цикла */
				}
			}
			if (i < cnt) {             /* ввод прервался: массив заполнен не до конца */
				printf("Ошибка ввода\n");
				n = 0;
				break;
			}
			if (fn == 1)
				func_set(func_y, a, b, mas_x, cnt, mas_res, mas_ok);
			else
				func_set(func_v, a, b, mas_x, cnt, mas_res, mas_ok);
			n = cnt;                   /* массив заполнен - запоминаем размер */
			show = 1;
			break;
		case 7:                        /* 10 значений с шагом */
			printf("Какую функцию считать?\n");
			printf("1. Y\n");
			printf("2. V\n");
			printf("Ваш выбор: ");
			if (scanf("%d", &fn) != 1 || (fn != 1 && fn != 2)) {
				while (getchar() != '\n');
				printf("Ошибка ввода\n");
				break;
			}
			printf("Введите начало xn и шаг h: ");
			if (scanf("%lf %lf", &xn, &h) != 2) {
				while (getchar() != '\n');
				printf("Ошибка ввода\n");
				break;
			}
			xk = xn + 9 * h;           /* 10 точек: xn и ещё 9 шагов */
			if (fn == 1)
				n = func_tabl(func_y, xn, xk, h, 4, a, b,
					mas_x, mas_res, mas_ok);
			else
				n = func_tabl(func_v, xn, xk, h, 4, a, b,
					mas_x, mas_res, mas_ok);
			show = 1;
			break;
		case 8:                         /* случайные иксы */
			printf("Какую функцию считать?\n");
			printf("1. Y\n");
			printf("2. V\n");
			printf("Ваш выбор: ");
			if (scanf("%d", &fn) != 1 || (fn != 1 && fn != 2)) {
				while (getchar() != '\n');
				printf("Ошибка ввода\n");
				break;
			}
			printf("Сколько будет x? ");
			if (scanf("%d", &cnt) != 1 || cnt < 1 || cnt > N_MAX) {
				while (getchar() != '\n');
				printf("Неверное количество (от 1 до %d)\n", N_MAX);
				break;
			}
			printf("Введите xmin и xmax: ");
			if (scanf("%lf %lf", &xn, &xk) != 2) {
				while (getchar() != '\n');
				printf("Ошибка ввода\n");
				break;
			}
			for (i = 0; i < cnt; i++) {
				mas_x[i] = func_rand(xn, xk);
			}
			if (fn == 1)
				func_set(func_y, a, b, mas_x, cnt, mas_res, mas_ok);
			else
				func_set(func_v, a, b, mas_x, cnt, mas_res, mas_ok);
			n = cnt;
			show = 1;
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
		/* общий вывод таблицы для пунктов 3, 4, 6, 7, 8 */
		if (show == 1) {
			if (n == -1) {
				printf("Точек больше %d, увеличьте шаг\n", N_MAX);
				n = 0;
			}
			else if (n == 0) {
				printf("Нет точек: проверьте интервал и шаг\n");
			}
			else {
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
	return 0;
}

/* вычисляет Y(x) по формуле заданной для варианта
 * x, a, b - аргумент и параметры
 * pok - адрес признака ОДЗ: 1, если x входит в ОДЗ; 0, если нет
 * ОДЗ: x != 0 и |x| != 0.5, сравнение с допуском EPS
 * возвращает значение Y(x); вне ОДЗ возвращает 0 */
double func_y(double x, double a, double b, int *pok) {
	if (fabs(x) < EPS || fabs(fabs(x) - 0.5) < EPS) {
		*pok = 0;
		return 0;
	}
	else {
		*pok = 1;
		return (a - exp(b * x)) / log(fabs(2 * x));
	}
}

/* вычисляет кусочную функцию V(x):
 *   1 + sqrt|cos x|, если x > 1
 *   x + 1,           если -0.5 <= x <= 1
 *   1 - x^2,         если x < -0.5
 * x - аргумент, pok - адрес признака ОДЗ (всегда 1: V определена при любом x)
 * a, b не используются, нужны для совпадения с типом TFun
 * возвращает значение V(x) */
double func_v(double x, double a, double b, int *pok) {
	*pok = 1;
	if (x > 1) {
		return 1 + sqrt(fabs(cos(x)));
	}
	else if (x >= -0.5 && x <= 1) {
		return x + 1;
	}
	else {
		return 1 - x * x;
	}
}

/* заполняет таблицу значений функции f на интервале от xn до xk с шагом h
 * type - вид интервала: 1 (xn,xk), 2 [xn,xk), 3 (xn,xk], 4 [xn,xk]
 * каждый x проверяется на попадание в интервал с допуском EPS
 * x считается как x0 + n*h, чтобы не копились ошибки округления
 * a, b - параметры функции;
 * px, pres, pok - массивы иксов, значений и признаков ОДЗ
 * возвращает количество посчитанных точек;
 * 0 - неверный шаг или вид интервала; -1 - точек больше N_MAX */
int func_tabl(TFun f, double xn, double xk, double h, int type,
	double a, double b, double *px, double *pres, int *pok) {
	int n = 0; /* число посчитанных точек */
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
		if (n == N_MAX)
			return -1;
		px[n] = x;
		pres[n] = f(x, a, b, &pok[n]);
		n++;
		x = x0 + n * h;
	}
	return n;
}

/* ищет наименьшее и наибольшее значение функции в таблице
 * pres, pok - массивы значений и признаков ОДЗ, n - число точек
 * pmin, pmax - адреса для минимума и максимума
 * возвращает число точек, входящих в ОДЗ */
int func_minmax(double *pres, int *pok, int n, double *pmin, double *pmax) {
	int k = 0; /* хорошие точки */
	int i = 0; /* счётчик для цикла */
	for (i = 0; i < n; i++) {
		if (pok[i] == 0)
			continue;
		if (k == 0) {
			*pmin = pres[i];
			*pmax = pres[i];
		}
		else {
			if (pres[i] < *pmin)
				*pmin = pres[i];
			if (pres[i] > *pmax)
				*pmax = pres[i];
		}
		k++;
	}
	return k;
}

/* переводит значение функции в номер столбца для графика
 * y - значение, ymin и ymax - границы значений на графике
 * возвращает номер столбца от 0 до WIDTH - 1 */
int func_col(double y, double ymin, double ymax) {
	if (ymax == ymin)
		return 0;
	return (int)((y - ymin) / (ymax - ymin) * (WIDTH - 1));
}

/* считает функцию f для каждого x из готового набора
 * px - массив иксов, n - их количество
 * pres, pok - массивы для значений и признаков ОДЗ */
void func_set(TFun f, double a, double b, double *px, int n, double *pres, int *pok) {
	int i;
	for (i = 0; i < n; i++) {
		pres[i] = f(px[i], a, b, &pok[i]);
	}
}

/* возвращает случайное число на интервале от xmin до xmax */
double func_rand(double xmin, double xmax) {
	return xmin + (xmax - xmin) * rand() / RAND_MAX;
}

/* перемножает значения функции с чётными номерами (2, 4, 6...)
 * номера считаются с 1, в масиве это индексы 1, 3, 5...
 * пропускает точки вне ОДЗ
 * pprod - адрес для произведения
 * возвращает число перемноженных элементов */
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
