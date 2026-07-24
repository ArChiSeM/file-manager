//File_manager.h
#pragma once //для предотвращения повтора
#define _CRT_SECURE_NO_WARNINGS //отключение сообщений об ошибках при использование класических функций
#define BUF_SIZE 104857600 //размер буфера (в пределах 100 МБ) для функции copy_file()

//подключение библиотек (зависимостей)
#include <iostream> //библиотека ввода-вывода
#include <fstream> //библиотека для работы с файлами (есть файловые потоки)
#include <stdio.h> //библиотека языка C для ввода-вывода (есть работа с файлами)
#include <io.h> //библиотека для доступа к файлам (библиотека ввода-вывода, C-образная)
#include <cstring> //библиотека для работы со строками (функции, библиотека из C++, есть string.h)
#include <string> //библиотека класса string
#include <vector> //библиотека класса vector
#include <Windows.h> //системная библиотека Windows OS (для кодировок и некоторых команд)
#include <cstdlib> //системная библиотека (из C++), имеющая команды из cmd (командная строка) есть stdlib.h
#include <iomanip> //библиотека для манипуляций ввода-вывода (для функции setw(), возвращает int, где на n-кол-во прибавляет пробел)
#include <conio.h> //библиотека для единственной функции -> _getch() (возвращает нажатие на абсолютно любую клавишу)
#include <time.h> //для функции rand() (для массивов)
#include <direct.h> //библиотека для работы с директориями (из языка C)
#include <stdexcept> //библиотека для исключений
#include <filesystem> //библиотека для работы с файлами (C++17 и выше)
//#include <xmemory>
//#include <corecrt_io.h>
//#include <iosfwd>
//#include <utility>


//подключение объявлений (пространства имён)
using std::cout, std::clog, std::cerr, std::cin, std::endl;
using std::ostream, std::istream, std::ofstream, std::ifstream, std::fstream, std::string, std::vector,
std::exception, std::runtime_error, std::ios, std::streamsize;
using std::move;
//using std::basic_ofstream, std::basic_ifstream, std::basic_fstream;
//using std::numeric_limits;

namespace FS = std::filesystem; //fs - использование переменной fs как std::filesystem -> fs как пространство имён namespace 
//для find_directory() и delete_directory()

//проверка типа данных size_t на архитектуру (заморожено)
/*#ifdef _WIN64
	typedef size_t ULL;
#else
	typedef size_t U;
#endif*/

//основной класс - File_manager
class File_manager {
private:
	string path; //поле, обозначающее полный путь (от корневого каталога к файлу/директории, объект класса string)

public:
	File_manager(); //конструктор по умолчанию (без параметров)
	File_manager(string _path); //конструктор с параметрами
	File_manager(const File_manager& _LvalREF); //конструктор копирования
	File_manager(File_manager&& _RvalREF) noexcept; //конструктор перемещения
	~File_manager(); //деструктор

	void create_file(); //сеттер создания файла
	void rename_file(); //сеттер переименования файла
	void copy_file(const string source, const string destination); //сеттер копирования файла
	void move_file(); //сеттер перемещения файла
	void find_file(); //сеттер нахождения файла
	void delete_file(); //сеттер удаления файла

	void create_directory(); //сеттер создания папки
	void rename_directory(); //сеттер переименования папки
	void copy_directory(const string source, const string destination); //сеттер копирования папки
	void move_directory(); //сеттер перемещения папки
	void find_directory(); //сеттер нахождения папки
	void delete_directory(); //сеттер удаления папки

	//геттеры не нужны (есть find_file()/find_directory())
	void show_file(string)const = delete;
	void show_directory(string)const = delete;

	friend ostream& operator<<(ostream& out, const File_manager object); //перегрузка оператора вывода
	friend istream& operator>>(istream& in, File_manager object); //перегрузка оператора ввода

};
int set_color(int color); //функция изменения цвета при выводе на экран данных (прототип глобальной функции)
