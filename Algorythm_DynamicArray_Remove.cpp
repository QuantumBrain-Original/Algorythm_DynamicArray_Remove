#include <iostream>
#include <Windows.h>

int* remove_dynamic_array_head(int* arr, int& logical_size, int& actual_size)
{
	if (logical_size > 0)
	{
		if ((logical_size - 1) > (actual_size / 3))
		{
			for (int i = 0; i < logical_size - 1; i++)
				arr[i] = arr[i + 1];
		}
		else
		{
			int new_actual_size = actual_size / 3;
			int* tempArr = new int[new_actual_size];

			for (int i = 0; i < logical_size - 1; i++)
				tempArr[i] = arr[i + 1];

			actual_size = new_actual_size;
			delete[] arr;
			arr = tempArr;
		}
		logical_size--;
	}

	return arr;
}

void print_dynamic_array(int* arr, int logical_size, int actual_size)
{
	for (int i = 0; i < actual_size; i++)
	{
		if (i < logical_size)
			std::cout << arr[i] << " ";
		else
			std::cout << "_ ";
	}
	std::cout << std::endl;
}

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	setlocale(LC_ALL, "Russian");

	int actual_size = 0, logical_size = 0;
	std::string answer;

	std::cout << "Введите фактический размер массива: ";
	std::cin >> actual_size;

	while (true)
	{
		std::cout << "Введите логический размер массива: ";
		std::cin >> logical_size;

		if (logical_size > actual_size)
			std::cout << "Ошибка! Логический размер массива не может превышать фактический!" << std::endl;
		else
			break;
	}

	int* arr = new int[actual_size];

	for (int i = 0; i < logical_size; i++)
	{
		std::cout << "Введите arr[" << i << "]: ";
		std::cin >> arr[i];
	}

	do
	{
		std::cout << "Динамический массив: ";
		print_dynamic_array(arr, logical_size, actual_size);

		std::cout << "Удалить первый элемент? ";
		std::cin >> answer;

		if ((answer == "да"))
		{
			if (logical_size > 1)
				arr = remove_dynamic_array_head(arr, logical_size, actual_size);
			else
			{
				std::cout << "Невозможно удалить первый элемент, так как массив пустой. До свидания!";
				break;
			}
		}
		else if(answer == "нет")
		{
			std::cout << "Спасибо! Ваш массив: ";
			print_dynamic_array(arr, logical_size, actual_size);
			break;
		}

	} while (answer != "нет");

	delete[] arr;
}
