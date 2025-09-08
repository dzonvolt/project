#include <iostream>
#include <locale.h>
#include <time.h>

int sum2(int a, int b) {
	return a + b;
}


int main() {
	//setlocale(LC_ALL, "");

	int a, b, c;
	std::cout << "Введите 3 числа: ";
	if (!(std::cin >> a >> b >> c))std::cout << "неверный ввод" << std::endl;
	else {
		std::cout << "Сумма трёх чисел: " << sum2(sum2(a, b), c) << std::endl;
	}

	return 0;
}
