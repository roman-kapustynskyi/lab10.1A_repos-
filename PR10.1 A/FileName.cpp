#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

enum Spec { KN, INF, ME, FI, TN };

struct Student {
	string prizv;
	int kurs;
	Spec spec;
	int fizyka;
	int matematika;
	int informatyka;
};

void Create(Student* p, const int N) {
	for (int i = 0; i < N; i++) {
		cout << "Студент № " << i + 1 << endl;
		cin.ignore();
		cout << "прізвище: ";
		getline(cin, p[i].prizv);
		cout << "курс: ";
		cin >> p[i].kurs;
		cout << "спеціальність (0 - КН, 1 - Інформатика, 2 - МЕ, 3 - ФІ, 4 - ТН): ";
		int x;
		cin >> x;
		while (x < 0 || x > 4) {
			cout << "Помилка! Введіть число від 0 до 4: ";
			cin >> x;
		}
		p[i].spec = (Spec)x;
		cout << "фізика: ";
		cin >> p[i].fizyka;
		cout << "математика: ";
		cin >> p[i].matematika;
		cout << "інформатика: ";
		cin >> p[i].informatyka;
	}
}

void Print(Student* p, const int N) {
	string specStr[] = { "КН", "Інформатика", "МЕ", "ФІ", "ТН" };

	cout << string(82, '=') << endl;
	cout << "| № | Прізвище        | Курс | Спеціальність | Фізика | Математика | Інформатика |" << endl;
	cout << string(82, '-') << endl;

	for (int i = 0; i < N; i++) {
		cout << "| " << setw(1) << right << i + 1 << " ";
		cout << "| " << setw(15) << left << p[i].prizv << " ";
		cout << "| " << setw(4) << right << p[i].kurs << " ";
		cout << "| " << setw(13) << left << specStr[p[i].spec] << " ";
		cout << "| " << setw(6) << right << p[i].fizyka << " ";
		cout << "| " << setw(10) << right << p[i].matematika << " ";
		cout << "| " << setw(11) << right << p[i].informatyka << " |" << endl;
	}
	cout << string(82, '=') << endl;
}

void CountSatisfactory(Student* p, const int N, int& fizyka, int& matematika, int& informatyka) {
	fizyka = 0;
	matematika = 0;
	informatyka = 0;

	for (int i = 0; i < N; i++) {
		if (p[i].fizyka == 3) {
			fizyka++;
		}
		if (p[i].matematika == 3) {
			matematika++;
		}
		if (p[i].informatyka == 3) {
			informatyka++;
		}
	}
}

void PrintGoodStudents(Student* p, const int N) {
	for (int i = 0; i < N; i++) {
		if (((p[i].matematika == 4) || (p[i].matematika == 5)) &&
			((p[i].fizyka == 4) || (p[i].fizyka == 5))) {
			cout << "прізвище студента: " << p[i].prizv << endl;
		}
	}
}

int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	int N;
	cout << "Кількість студентів: ";
	cin >> N;

	Student* p = new Student[N];
	Create(p, N);
	Print(p, N);

	int fizyka, matematika, informatyka;
	CountSatisfactory(p, N, fizyka, matematika, informatyka);

	cout << "\nКількість оцінок «задовільно» (3) з кожного предмета:" << endl;
	cout << "Фізика: " << fizyka << endl;
	cout << "Математика: " << matematika << endl;
	cout << "Інформатика: " << informatyka << endl;

	cout << "\nСтуденти з оцінками 4 або 5 з фізики та математики:" << endl;
	PrintGoodStudents(p, N);

	delete[] p;
	return 0;
}