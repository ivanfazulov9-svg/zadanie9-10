// занятие 9,10 вариант 20 
//#include "stdafx.h"
#include <windows.h>
#include <iostream>
#include <fstream>
#include <string>
using namespace std;


enum genre { фэнтэзи, боевик, драма, мелодрама, история, биография, фантастика, вестерн, триллер, ужасы };
char tip[10][30] = { "фэнтэзи", "боевик", "драма", "мелодрама", "история", "биография", "фантастика", "вестерн", "триллер", "ужасы" };
struct films {
	char name[60];
	char director[40];
	genre tip;
	int released;
	int duration;
	int cost;
	float rating;
	char main_actor[40];
};

// функция для вывода всех фильмов
void print(films film) {
	printf("%-30s \t %-20s \t %-8s \t %-8i \t %-15i \t %-15i \t %.1f \t %-6s \n", film.name, film.director, tip[film.tip], film.released, film.duration, film.cost, film.rating, film.main_actor);
}
//функция копирования фильмов с киану ривзом в отдельный массив структур 
int filterKeanu(films arr[], int size, films arrKeanu[])
{
	int k = 0; // будущий размер массива структур фильмов с киану ривзом
	for (int i = 0; i < size; i++)
	{
		if (strcmp(arr[i].main_actor, "Киану Ривз") == 0)
		{
			arrKeanu[k] = arr[i];
			k++;
		}
	}
	return k;
}
//функция сортировки фильмов по имени режиссера в алфавитном порядке
void sortDirector(films arr[], int size)
{
	for (int i = 0; i < size - 1; i++)
	{
		for (int j = i + 1; j < size; j++)
		{
			if (strcmp(arr[i].director, arr[j].director) > 0)
			{
				swap(arr[i], arr[j]); // меняем местами структуры
			}
		}
	}
}

void printName(films arr[], int size, char name[])
{
	for (int i = 0; i < size; i++)
	{
		if (strcmp(name, arr[i].name) == 0)
		{
			cout << "Вот данные по вашему фильму\n";
			print(arr[i]);
		}
	}
}
// вывод 3 бюджетных мелодрам
void printMelodrama(films arr[], int size) {
	films melodramas[30];
	int count = 0;

	for (int i = 0; i < size; i++) {
		if (arr[i].tip == мелодрама) {
			melodramas[count] = arr[i];
			count++;
		}
	}
	if (count == 0) {
		cout << "\nМелодрамы не найдены.\n";
		return;
	}

	for (int i = 0; i < count - 1; i++) {
		for (int j = i + 1; j < count; j++) {
			if (melodramas[i].cost > melodramas[j].cost) {
				swap(melodramas[i], melodramas[j]);
			}
		}
	}

	cout << "\nТри самых бюджетных мелодрамы:\n";
	int n = count < 3 ? count : 3;
	for (int i = 0; i < n; i++) {
		print(melodramas[i]);
	}
}

// редактирование фильма
void editFilm(films& film) {
	cout << "\nРедактирование фильма \"" << film.name << "\"\n";
	cout << "Вводите новые значения. Чтобы оставить прежнее, просто нажмите Enter.\n";

	char a[100];

	// Название
	cout << "Название фильма [" << film.name << "]: ";
	cin.getline(a, 60);
	if (strlen(a) > 0) {
		strcpy_s(film.name, sizeof(film.name), a);
	}

	// Режиссёр
	cout << "Режиссёр [" << film.director << "]: ";
	cin.getline(a, 40);
	if (strlen(a) > 0) {
		strcpy_s(film.director, sizeof(film.director), a);
	}

	// Жанр
	cout << "\nВыберите жанр (введите номер):\n";
	for (int i = 0; i < 10; i++) {
		cout << i << " - " << tip[i] << "\n";
	}
	cout << "Текущий жанр: " << tip[film.tip] << " (" << film.tip << ")\n";
	cout << "Новый жанр (номер) [Enter для пропуска]: ";
	cin.getline(a, 10);
	if (strlen(a) > 0) {
		int g = atoi(a);
		if (g >= 0 && g <= 9) {
			film.tip = (genre)g;
		}
		else {
			cout << "Неверный номер, жанр не изменён.\n";
		}
	}

	// Год выпуска
	cout << "Год выпуска [" << film.released << "]: ";
	cin.getline(a, 10);
	if (strlen(a) > 0) {
		film.released = atoi(a);
	}

	// Продолжительность
	cout << "Продолжительность (мин) [" << film.duration << "]: ";
	cin.getline(a, 10);
	if (strlen(a) > 0) {
		film.duration = atoi(a);
	}

	// Бюджет
	cout << "Бюджет ($) [" << film.cost << "]: ";
	cin.getline(a, 15);
	if (strlen(a) > 0) {
		film.cost = atoi(a);
	}

	// Рейтинг
	cout << "Рейтинг [" << film.rating << "]: ";
	cin.getline(a, 10);
	if (strlen(a) > 0) {
		film.rating = (float)atof(a);
	}

	// Главный актёр
	cout << "Главный актёр [" << film.main_actor << "]: ";
	cin.getline(a, 40);
	if (strlen(a) > 0) {
		strcpy_s(film.main_actor, sizeof(film.main_actor), a);
	}

	cout << "Редактирование завершено.\n";
}

int filterMarvel(films arr[], int size, films arrMarvel[]) {
	int k = 0;
	for (int i = 0; i < size; i++) {
		if (arr[i].tip == фантастика && strstr(arr[i].name, "Мстители") != 0) {
			arrMarvel[k++] = arr[i];
		}
	}
	return k;
}


//задание 10

void loadDurationsFromFile(films arr[], int size, const char* filename) {
	ifstream fin(filename);
	if (!fin.is_open()) {
		cout << "Ошибка открытия текстового файла " << filename << endl;
		return;
	}

	string line;
	int updated = 0;
	while (getline(fin, line)) {
		if (line.empty()) continue;
		size_t lastSpace = line.find_last_of(' ');
		if (lastSpace == string::npos) {
			// Нет пробела - строка некорректна
			continue;
		}


		string name = line.substr(0, lastSpace);
		string durationStr = line.substr(lastSpace + 1);
		int duration = atoi(durationStr.c_str());
		for (int i = 0; i < size; i++) {
			if (name == arr[i].name) {
				arr[i].duration = duration;
				updated++;
				break;
			}
		}
	}
	fin.close();
	cout << "Обновлено продолжительностей: " << updated << " из файла " << filename << endl;
}
//Задание 2. Запись массива структур в бинарный файл.

bool saveToBinaryFile(films arr[], int size, const char* filename) {
	ofstream fout(filename, ios::binary);
	if (!fout.is_open()) {
		cout << "Ошибка создания бинарного файла " << filename << endl;
		return false;
	}
	fout.write((char*)arr, size * sizeof(films));
	fout.close();
	cout << "Массив структур записан в бинарный файл " << filename << endl;
	return true;
}

//чтение массива структур из бинарного файла.
int loadFromBinaryFile(films arr[], int maxSize, const char* filename) {
	ifstream fin(filename, ios::binary);
	if (!fin.is_open()) {
		cout << "Ошибка открытия бинарного файла " << filename << endl;
		return 0;
	}
	fin.seekg(0, ios::end);
	int fileSize = (int)fin.tellg();
	int count = fileSize / sizeof(films);
	if (count > maxSize) count = maxSize;
	fin.seekg(0, ios::beg);
	fin.read((char*)arr, count * sizeof(films));
	fin.close();
	cout << "Прочитано " << count << " записей из бинарного файла " << filename << endl;
	return count;
}


void main() {
	char name[60];
	int k = 0;
	int index = 0;
	int const S = 30;
	int currentSize = 20;
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	setlocale(LC_ALL, "");
	films film[S];
	films filmKeanu[5];
	films filmMarvel[5];
	//фэнтэзи=0, боевик=1, драма=2, мелодрама=3, история=4, биография=5, фантастика=6, вестерн=7, триллер=8, ужасы=9
	film[0] = { "Константин: Повелитель тьмы", "Фрэнсис Лоуренс", genre(0), 2005, 121, 100000000, 7.9, "Киану Ривз" };
	film[1] = { "Джон Уик", "Чад Стахелски", genre(1), 2014, 101, 20000000, 7, "Киану Ривз" };
	film[2] = { "Джанго освобожденный", "Квентин Тарантино", genre(7), 2012, 165, 100000000, 8.3, "Брэд Питт" };
	film[3] = { "Адвокат дъявола", "Квентин Тарантино", genre(8), 1997, 144, 57000000, 7.4, "Киану Ривз" };
	film[4] = { "Брат", "Алексей Балабанов", genre(2), 1997, 96, 99600, 7.7, "Данила Бодров" };
	film[5] = { "Гладиатор", "Ридли Скотт", genre(4), 2000, 145, 103000000, 7.7, "Рассел Кроу" };
	film[6] = { "Собачье сердце", "Владимир Бортко", genre(2), 1988, 136, 60000, 7.7, "Владимир Толоконников" };
	film[7] = { "Титаник", "Джеймс Кэмерон", genre(3), 1997, 194, 200000000, 7.5, "Леонардо ДиКаприо" };
	film[8] = { "Унесённые ветром", "Виктор Флеминг", genre(3), 1939, 222, 3970000, 7.7, "Вивьен Ли" };
	film[9] = { "Девчата", "Юрий Чулюкин", genre(3), 1961, 92, 50000, 7.5, "Надежда Румянцева" };
	film[10] = { "Пятый элемент", "Фрэнсис Лоуренс", genre(6), 1997, 126, 90000000, 7.7, "Брюс Уиллис" };
	film[11] = { "Укрощение строптивого", "Франко Кастеллано", genre(3), 1980, 107, 800000, 7.4, "Адриано Челентано" };
	film[12] = { "Мстители: Война Бесконечности", "Энтони Руссо", genre(6), 2018, 149, 321000000, 7.3, "Роберт Дауни мл." };
	film[13] = { "Мстители: Финал", "Энтони Руссо", genre(6), 2019, 181, 356000000, 7.3, "Роберт Дауни мл." };
	film[14] = { "Оппенгеймер", "Кристофер Нолан", genre(5), 2023, 180, 100000000, 7.1, "Киллиан Мёрфи" };
	film[15] = { "Чужие", "Джеймс Кэмерон", genre(9), 1986, 137, 18500000, 7.1, "Сигурни Уивер" };
	film[16] = { "Мстители: Эра Альтрона", "Джосс Уидон", genre(6), 2015, 141, 250000000, 7.3, "Роберт Дауни мл." };
	film[17] = { "Старикам тут не место", "Итан Коэн", genre(8), 2007, 122, 25000000, 7.2, "Томми Ли Джонс" };
	film[18] = { "Сталкер", "Андрей Тарковский", genre(6), 1979, 163, 104000, 7.2, "Александр Кайдановский" };
	film[19] = { "Рэмбо: Первая кровь", "Тед Котчефф", genre(1), 1982, 99, 15000000, 7.9, "Сильвестр Сталлоне" };

	//вывод заголовка
	printf("%-30s \t %-20s \t %-8s \t %-8s \t %-15s \t %-6s \t %-6s \t %-6s \n\n", "Название фильма", "Режиссер", "Тип фильма", "Год выпуска", "Продолжительность (мин.)", "Бюджет ($)", "Рейтинг", "Главный актер");
	//вывод всех фильмов
	for (int i = 0; i < currentSize; i++)
	{
		print(film[i]);
	}
	cout << "\n";


	// фильтр по актеру Киану Ривз и копирование фильмов из структурного массива film в filmKeanu
	k = filterKeanu(film, currentSize, filmKeanu);
	// сортировка по режиссеру 
	sortDirector(filmKeanu, k);
	cout << "\n";
	// вывод фильмов с Киану Ривзом отсортированного по имени режиссера в алфавитном порядке
	cout << "Фильмы с Киану Ривзом, отсортированные по имени режиссера в алфавитном порядке" << endl;
	for (int i = 0; i < k; i++)
	{
		print(filmKeanu[i]);
	}
	// вывод данных по фильму исходя из его названия
	cout << "Введите название фильма, для которого надо вывести всю информацию" << '\n';
	cin.getline(name, 60);
	printName(film, currentSize, name);

	//вывод 3 самых бюджетных мелодрам
	printMelodrama(film, currentSize);

	cout << "\nВведите индекс фильма, который хотите редактировать (0-19): ";
	cin >> index;
	cin.ignore(); // очищаем буфер после ввода числа
	if (index >= 0 && index < currentSize) {
		editFilm(film[index]);
		cout << "\nОбновлённая информация о фильме:\n";
		print(film[index]);
	}
	else {
		cout << "Некорректный индекс!\n";
	}

	//вывод фильмов про мстителей в отдельный массив
	cout << "Фильмы про мстителей\n";
	int mCount = filterMarvel(film, currentSize, filmMarvel);
	for (int i = 0; i < mCount; i++)
	{
		print(filmMarvel[i]);
	}

	// работа с файлами

	loadDurationsFromFile(film, currentSize, "zadanie10.txt");
	cout << "\nДанные после чтения из текстового файла:\n";
	for (int i = 0; i < currentSize; i++) {
		print(film[i]);
	}
	cout << "\n";

	// 2. Бинарная запись и чтение
	saveToBinaryFile(film, currentSize, "films.bin");

	films loadedFilms[S];
	int loadedCount = loadFromBinaryFile(loadedFilms, S, "films.bin");
	cout << "\nДанные, прочитанные из бинарного файла:\n";
	for (int i = 0; i < loadedCount; i++) {
		print(loadedFilms[i]);
	}

	system("pause");

}