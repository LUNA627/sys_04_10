// prack_3.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include<locale>
#include <string>

using namespace std;


struct Book {
	char city[50];
	char publishingHouse[50];
	int year;
};

struct Magazine {
	char magazineTitle[50];
	int year;
	int number;
};

union Association {
	Book book;
	Magazine magazine;
};

struct Publication {
	char author[50];
	char title[50];
	char type;

	Association association;
};





void PtintAll(Publication pub[], int n) {
	setlocale(LC_ALL, "Russian");
	std::cout << endl;
	std::cout << "\n---Список всех публикаций---\n";

	for (int i = 0; i < n; i++) {
		std::cout << "\nАвтор: " << pub[i].author << endl;
		std::cout << "Название: " << pub[i].title << endl;

		if (pub[i].type == 'b') {
			std::cout << "Город издания: " << pub[i].association.book.city << endl;
			std::cout << "Издательство: " << pub[i].association.book.publishingHouse << endl;
			std::cout << "Год издания: " << pub[i].association.book.year << endl;
		}
		else if (pub[i].type == 'm') {
			std::cout << "Журнал: " << pub[i].association.magazine.magazineTitle << endl;
			std::cout << "Год издания: " << pub[i].association.magazine.year << endl;
			std::cout << "Номер: " << pub[i].association.magazine.number << endl;
		}
	}
}



void PrintMagazine(Publication pub[], int n) {
	setlocale(LC_ALL, "Russian");
	std::cout << endl;
	std::cout << "\n---Список журналов---\n";
	bool found = false;

	for (int i = 0; i < n; i++) {

		if (pub[i].type == 'm') {
			std::cout << "Автор: " << pub[i].author << endl;
			std::cout << "Название: " << pub[i].title << endl;
			std::cout << "Журнал: " << pub[i].association.magazine.magazineTitle << endl;
			std::cout << "Год издания: " << pub[i].association.magazine.year << endl;
			std::cout << "Номер: " << pub[i].association.magazine.number << endl;
			found = true;
		}
	}

	if (!found) {
		std::cout << "Журналы не найдены.";
	}

}
 

void sortByF(Publication pub[], int n) {
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - i - 1; i++) {
			if (strcmp(pub[j].author, pub[j + 1].author) > 0) {
				Publication temp = pub[j];
				pub[j] = pub[j + 1];
				pub[j + 1] = temp;
			}
		}
	}
}

int main()
{
	setlocale(LC_ALL, "Russian");

	string num;

	std::cout << "Введите количество публикаций: ";
	cin >> num;

	try {
		int n = stoi(num);


		Publication* publication = new Publication[n];


		char choice;

		for (int i = 0; i < n; i++) {
			std::cout << "\n---Публикация " << i + 1 << "---" << endl;

			std::cout << "Автор: ";
			cin.ignore();
			cin.getline(publication[i].author, 50);

			std::cout << "Название произведения: ";
			cin.getline(publication[i].title, 50);


			std::cout << "Тип публикации (b - книга; m - журнал): ";
			cin >> choice;
			publication[i].type = tolower(choice);

			if (publication[i].type == 'b') {
				std::cout << "Город издания: ";
				cin.ignore();
				cin.getline(publication[i].association.book.city, 50);

				std::cout << "Издательство: ";
				cin.ignore();
				cin.getline(publication[i].association.book.publishingHouse, 50);

				std::cout << "Год издания: ";
				cin.ignore();
				cin >> publication[i].association.book.year;

			}
			else if (publication[i].type == 'm') {
				std::cout << "Название журнала: ";
				cin.ignore();
				cin.getline(publication[i].association.magazine.magazineTitle, 50);

				std::cout << "Год издания: ";
				cin >> publication[i].association.magazine.year;

				std::cout << "Номер журнала: ";
				cin >> publication[i].association.magazine.number;

			}
			else {
				std::cout << "Ошибка. Попробуйте снова" << endl;
				i--;
			}
		}

		PtintAll(publication, n);

		std::cout << "\n---Сортировка по Фамилии автора---\n";
		sortByF(publication, n);
		PtintAll(publication, n);
		PrintMagazine(publication, n);



		delete[] publication;

		publication = nullptr;

		return 0;
	}
	catch (const invalid_argument& e) {
		std::cout << "Ввод не является числом." << endl;
	}


}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
