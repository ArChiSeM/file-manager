//File_manager.cpp
#include "File_manager.h"                                    // подключение файла File_manager.h с целью связать реализацию класса

File_manager::File_manager() : path("") {};                  //конструктор по умолчанию (без параметров, инициализаруем нулями)

File_manager::File_manager(string _path) : path{ _path } {}; //конструктор с параметрами

File_manager::File_manager(const File_manager& _LvalREF) : path{ _LvalREF.path } {}; //конструктор копирования
//основной смысл конструктора копирования - скопировать данные из одного объекта в другой объект


//конструктор перемещения
File_manager::File_manager(File_manager&& _RvalREF) noexcept : path{ move(_RvalREF.path) }
{
	_RvalREF.path.clear();
}
//основной смысл конструктора перемещения тот же, что и с конструктором копирования, но также нужно обнулить (удалить) объекты
//noexcept - не выдавать исключения, std::move - перемещение

File_manager::~File_manager() {} //деструктор
//так как в классе нету ни одного объекта, имеющего указатель, то реализацию деструктора можно оставить пустой


void File_manager::create_file() { //сеттер создания файла
	string name; //создаём объект класса string 
	cout << "Введите полное имя файла (от корневого каталога): ";
	getline(cin, name); //"культурный" ввод для класса string

	fstream _fstr;              //создаём файловый двунаправленный поток класса fstream
	_fstr.open(name, ios::out); //создаём файл, ios::app тоже можно

	if (_fstr.is_open() == false) throw runtime_error("Ошибка: файл невозможно создать!"); //если не удаётся открыть - выдаём ошибку
	//is_open() - возвращает boolean (открыто - true, не открыто - false), runtime_error() лучше использовать, чем exception()

	char symbol; //создаём объект типа данных char (объект для выбора добавления в файл данных)
	cout << "\nНужно ли добавить в файл какие-то данные? (символ Y/y/Д/д - да, символ N/n/Н/н - нет): ";
	cin >> symbol;
	cin.ignore(MAX_PATH, '\n'); //ignore - очистка буфера (до \n - конца строки), MAX_PATH - дефайн с размером строки до 260 символов

	//создание переменных для сравнения символов
	const char* valid = "YyДдNnНн";  //строка допустимых символов, объект - указатель на константу типа данных char
	const char* valid_yes = "YyДд";  //строка с положительными символами, объект тот же
	const char* valid_no = "NnНн";   //строка с отрицательными символами, объект тот же

	if (strchr(valid, symbol) == nullptr) //если символ не совпадает, strchr - смотрит на первый используемый символ в строке
		throw runtime_error("Ошибка: некорректный ввод данных!"); //тогда выбрасываем ошибку о неправильном вводе данных 

	else if (strchr(valid_yes, symbol) != nullptr) { //если пользователь хочет добавить в файл данные
		char _symbol; //объект для выбора типа записи
		cout << "\nкакой тип записи хотите выбрать?: " << endl;
		cout << " - запись одного символа в файл -> 1;" << endl;
		cout << " - запись строки в файл -> 2;" << endl;
		cout << " - запись массива в файл -> 3" << endl;
		cout << "Ввод: "; cin >> _symbol;
		cin.ignore(MAX_PATH, '\n');

		const char* _valid = "123"; //строка допустимых символов

		if (strchr(_valid, _symbol) == nullptr)
			throw runtime_error("Ошибка: некорректный ввод данных!"); //выбрасываем ошибку, если некорректный ввод
		else if (_symbol == '1') { //если символ = 1 (можно через конструкцию switch-case)
			char __symbol;
			cout << "\nВведите символ: ";
			cin >> __symbol;
			cin.ignore(MAX_PATH, '\n');
			_fstr << __symbol; //через файловый поток добавляем записанный символ
			clog << "Символ " << __symbol << " успешно добавлен в файл!" << endl;
			Sleep(350); //для реалистичности
			clog << "\nФайл " << name << " успешно создан!" << endl;
		}
		else if (_symbol == '2') { //если символ = 2
			string _str;
			cout << "\nВведите строку: ";
			getline(cin, _str);
			_fstr << _str; //через файловый поток добавляем записанную строку
			clog << "Строка " << _str << " успешно добавлена в файл!" << endl;
			Sleep(350); //для реалистичности
			clog << "\nФайл " << name << " успешно создан!" << endl;
		}
		else if (_symbol == '3') { //если символ = 3
			char smb;
			cout << "\nС каким типом данных хотите сделать массив?: " << endl;
			cout << " - с типом данных int -> 1;" << endl;
			cout << " - с типом данных unsigned int -> 2;" << endl;
			cout << " - с типом данных double -> 3;" << endl;
			cout << " - с типом данных char -> 4;" << endl;
			cout << "Ввод: "; cin >> smb;
			cin.ignore(MAX_PATH, '\n');

			const size_t size = 5; //размер массива типа данных size_t
			cout << "\nВНИМАНИЕ: РАЗМЕР МАССИВА БУДЕТ РАВЕН 5! ТАКЖЕ БУДУТ СОЗДАНЫ РАНДОМНЫЕ ЧИСЛА И СИМВОЛЫ В МАССИВЕ!" << endl;

			const char* _Valid = "1234"; //строка допустимых значений (__valid - будет конфликт имён!)

			if (strchr(_Valid, smb) == nullptr) throw runtime_error("Ошибка: некорректный ввод данных!");
			else {
				switch (smb) {
				case '1': { //если символ = 1
					vector<int> array(size); //массив класса vector с типом данных int внутри и размером size
					for (int i = 0; i < size; i++) { //цикл for для массива 
						array[i] = rand() % (100 - (-99)) - 99; //добавляет "рандомные" числа в диапазоне от -99 до 99
						_fstr << array[i] << " ";
					}
					clog << "Массив успешно добавлен в файл!" << endl;
					Sleep(350); //для реалистичности
					clog << "\nФайл " << name << " успешно создан!" << endl;
					break; //для switch-case - обязательно, break выходит из блока кода
				}
				case '2': { //если символ = 2
					vector<unsigned int> array(size); //массив класса vector с типом данных unsigned int внутри и размером size
					for (int i = 0; i < size; i++) { //цикл for для массива 
						array[i] = rand() % (201 - 0) + 0; //добавляет "рандомные" числа в диапазоне от 0 до 200
						_fstr << array[i] << " ";
					}
					clog << "Массив успешно добавлен в файл!" << endl;
					Sleep(350); //для реалистичности
					clog << "\nФайл " << name << " успешно создан!" << endl;
					break;
				}
				case '3': { //если символ = 3
					vector<double> array(size); //массив класса vector с типом данных double внутри и размером size
					for (int i = 0; i < size; i++) { //цикл for для массива 
						array[i] = rand() % (99 - (-99)) - 99; //добавляет "рандомные" числа в диапазоне от -99 до 99
						_fstr << array[i] << " ";
					}
					clog << "Массив успешно добавлен в файл!" << endl;
					Sleep(350); //для реалистичности
					clog << "\nФайл " << name << " успешно создан!" << endl;
					break;
				}
				case '4': { //если символ = 4
					vector<char> array(size); //массив класса vector с типом данных char внутри и размером size
					for (int i = 0; i < size; i++) { //цикл for для массива 
						array[i] = rand() % (128 - 0) + 0; //добавляет "рандомные" числа в диапазоне от 0 до 127
						_fstr << array[i] << " ";
					}
					clog << "Массив успешно добавлен в файл!" << endl;
					Sleep(350); //для реалистичности
					clog << "\nФайл " << name << " успешно создан!" << endl;
					break;
				}
				}
			}
		}
	}
	else if (strchr(valid_no, symbol) != nullptr) clog << "\nФайл " << name << " успешно создан!" << endl;

	_fstr.close(); //закрываем файл (обязательно)
}
/* я использовал функцию strchr() с целью, чтобы избегать ошибки при сравнении (то есть я избегал ошибок, когда везде в условии -
одинаковые логические операторы)
*/


void File_manager::rename_file() { //сеттер переименования файла
	string name;
	cout << "Введите старое полное имя файла (от корневого каталога): ";
	getline(cin, name);

	string new_name; //создаём новый объект класса string для изменения имени файла
	cout << "Введите новое имя файла (только файла): ";
	getline(cin, new_name); //для string

	char _name[MAX_PATH]{}; //создаём объект типа данных char (путь от начала до последнего \\ (до last_position))
	strcpy_s(_name, name.c_str()); //копируем в _name старый путь
	const char* last_position = strrchr(_name, '\\'); //strrchr() - находит первый с конца нужный символ
	//присваиваем функцию к переменной, тип данных - указателю на константу типа данных char
	if (last_position != nullptr) { //если не пустая переменная
		size_t path_len = last_position - _name + 1; // + 1 - для нуль-терминатора
		_name[path_len] = '\0';
	} //то в переменную path_len (типа данных size_t) присваиваем путь до last_position, а после него - удаляем всё до конца

	char full_name[MAX_PATH]{}; //объект типа данных char для полного пути с новым именем
	strcpy_s(full_name, MAX_PATH, _name); //копируем в новую переменную путь до last_position
	strcat_s(full_name, MAX_PATH, new_name.c_str()); //потом добавляем новое имя с расширением 
	//strcpy() - копирование строки, strcat() - добавление новой строки в старую строку, подчерк _s - безопасная версия функций

	//процесс переименования
	if (rename(name.c_str(), full_name)) throw runtime_error("Ошибка: невозможно переименовать файл!"); //rename() - перемиенование
	//c_str() - преобразование из string в const char*
	else {
		path = full_name; //присваиваем полное новое имя к полю path
		cout << "Файл " << name << " успешно переименован!" << endl;
	}
}


void File_manager::copy_file(const string source, const string destination) { //сеттер копирования файла (с использованием нейросети)
	ifstream src; //создаём однонаправленный файловый поток на чтение src
	src.open(source, ios::in, ios::binary); //открываем файл на чтение в бинарном (двоичном) режиме
	if (src.is_open() == false) throw runtime_error("Ошибка: невозможно открыть копируемый файл!");

	ofstream dest; //создаём однонаправленный файловый поток на запись dest
	dest.open(destination, ios::out, ios::binary); //открываем на запись в бинарном (двоичном) режиме
	if (dest.is_open() == false) throw exception("Ошибка: невозможно открыть копируемый файл!");

	//определяем размер
	src.seekg(0, ios::end); //переходим в конец
	size_t length = src.tellg(); //tellg() - получает размер файла в байтах, из std::ifstream
	//streamsize length = src.tellg();
	src.seekg(0, ios::beg); //вернуться в начало

	char* data = new char[BUF_SIZE] {}; //создаём динамический массив (выделение памяти под буфер, дефайн BUF_SIZE - собственный)
	if (data == nullptr) throw runtime_error("Ошибка: не выделена память при создании буфера для копирования файла!");

	while (!src.eof()) { //пока не закончились данные
		src.read(data, BUF_SIZE); //чтение файла
		streamsize read_bytes = src.gcount(); //сколько прочитано "реальных" данных
		if (read_bytes == 0) break; //если ничего нету из прочитанных данных - выходим из цикла

		dest.write(data, read_bytes); //запись файла
	}

	if (src.bad()) { //проверка на ошибку чтения
		delete[] data;
		throw runtime_error("Ошибка: невозможно прочитать файл!");
	}

	src.close(); //закрытие потока
	dest.close(); //закрытие потока
	delete[] data; //удаляем память
	cout << "Файл " << source << " успешно скопирован в " << destination << " !" << endl;
}

void File_manager::move_file() { //сеттер перемещения файла
	string name;
	cout << "Введите полное имя файла (от корневого каталога): ";
	getline(cin, name);

	char name_file[MAX_PATH]{}; //объект типа данных char для хранения файла (названия файла)
	const char* last_position = strrchr(name.c_str(), '\\'); //находим первый с конца нужный символ, присваиваем функцию в переменную
	if (last_position != nullptr) strcpy_s(name_file, MAX_PATH, last_position + 1); //если переменная не пустая, то копируем название файла
	else strcpy_s(name_file, MAX_PATH, name.c_str()); //иначе копируем название файла из старой строки (name)

	string new_path; //объект, где будет новый путь
	cout << "Введите новый путь, где будет храниться файл: ";
	getline(cin, new_path);

	char full_name[MAX_PATH]{}; //создаём объект, где будет полное имя файла
	if (new_path[0] != '\0') { //если первый символ нового пути не пуст
		strcpy_s(full_name, MAX_PATH, new_path.c_str()); //то копируем в полное имя новый путь 
		size_t len = strlen(full_name); //создаём объект типа данных size_t и туда присваиваем размер строки полного имени
		if (full_name[len - 1] != '\\') strcat_s(full_name, MAX_PATH, "\\"); //если после полного имени (без названия файла) нету \\
										//то добавляем его 
		strcat_s(full_name, MAX_PATH, name_file); //и добавляем название файла
	}
	else strcpy_s(full_name, MAX_PATH, name_file); //иначе копируем название файла в полное имя 

	//проверяем
	if (rename(name.c_str(), full_name)) throw runtime_error("Ошибка: Не удалось переместить файл!");
	else {
		path = full_name;
		cout << "Файл " << name << " успешно перемещён!" << endl;
	}
}


void File_manager::find_file() { //сеттер поиска файла
	string name_path; //путь к директории
	cout << "Введите путь до директории, где вы будете искать файлы (от корневого каталога): ";
	getline(cin, name_path);

	if (strlen(name_path.c_str()) == 0) throw runtime_error("Ошибка: невозможно получить данные! Было введено 0 символов!");
	//выводим ошибку, если не было ничего введено

	string mask; //маска (*.* -> до точки - название файла, после - расширение)
	cout << "Введите маску для нахождения файлов (*.* -> название и расширение обязательны): ";
	getline(cin, mask);

	if (strlen(mask.c_str()) == 0) throw runtime_error("Ошибка: невозможно получить данные! Было введено 0 символов!");
	//если маска не была введена, то выводим ошибку

	string full_path; //полный путь с маской

	//можно, но это - бессмыслица -> будет неопределённое поведение (возможен краш программы!)
	/*strcpy_s(const_cast<char*>(full_path.c_str()), MAX_PATH, name_path.c_str());
	strcat_s(const_cast<char*>(full_path.c_str()), MAX_PATH, "\\");
	strcat_s(const_cast<char*>(full_path.c_str()), MAX_PATH, mask.c_str());

	const_cast - объект типа template (шаблона класса), который преобразовывает КОНСТАНТНЫЕ переменные в тот тип данных,
																						который нужен для дальнейшей работы
	то есть -> конструкция const_cast<char*>() - для объектов типа string (важно, чтобы объект был типа const char*
																					(через c_str() внутри функции)),
			-> для объектов типа char (где выше функция - move_file()) такого преобразования внутри функции не нужно!*/

			//лучше через конкатенацию строк
	full_path += name_path;
	full_path += "\\";
	full_path += mask;

	_finddata_t* files_info = new _finddata_t{}; //_finddata_t -> динамический объект структуры для хранения данных о файлах
	intptr_t handle = _findfirst(full_path.c_str(), files_info); //начало поиска, intptr_t - объект типа typedef __int64
	intptr_t may_we_work = handle; //для проверки закончились ли найденные файлы
	size_t count_files = 0; //счётчик количества найденных файлов

	while (may_we_work != EOF) { //EOF - дефайн, который превращается в -1 (находится в stdio.h)
		if (strcmp(files_info->name, ".") != 0 && strcmp(files_info->name, "..") != 0) { //если происходит поиск файлов
			count_files++; //увеличиваем количество найденных файлов, если нашли
			cout << "найден " << files_info->name << " с размером " << files_info->size << " байт" << endl; //выводим данные о файле
		} //strcmp() - сравнение двух строк
		may_we_work = _findnext(handle, files_info); //продолжаем искать
	}

	//EOF возвращает -1 тогда, когда выражение ложь
	if (handle != EOF) cout << "Всего в папке " << name_path << " было найдено " << count_files << " файлов" << endl;
	else throw runtime_error("Ошибка: В папке ничего не было найдено!");

	_findclose(handle); //закрываем доступ
	delete files_info; //обязательно (для работы с динамической памятью): удаляем данные внутри переменной
}


void File_manager::delete_file() { //сеттер удаления файла
	string name;
	cout << "Введите полное имя файла (от корневого каталога): ";
	getline(cin, name);

	/*if (ios::trunc) cout << "Содержимое файла успешно удалено!" << endl; //проверка на содержимое файла, ios::trunc - удаление содержимого
	else throw exception("Ошибка: Содержимое файла невозможно удалить!");*/

	if (remove(name.c_str())) throw runtime_error("Ошибка: Не удалось удалить файл!"); //remove() - удаляет файл
	else cout << "Файл " << name << " успешно удалён!" << endl;
}

void File_manager::create_directory() { //сеттер создания папки
	string name;
	cout << "Введите полное имя папки (от корневого каталога): ";
	getline(cin, name);

	if (_mkdir(name.c_str()) == EOF) throw runtime_error("Ошибка: невозможно создать папку!");
	//_mkdir() - функция создание папки, возвращает -1, если ложь и 0 - если истина
	else cout << "Папка " << name << " успешно создана!" << endl;

	char symbol;
	cout << "Вы хотите добавить в папку какие-либо файлы? (Y/y/Д/д - да, N/n/Н/н - нет): ";
	cin >> symbol;
	cin.ignore(MAX_PATH, '\n');

	const char* valid = "YyДдNnНн";  //строка допустимых символов, объект - указатель на константу типа данных char
	const char* valid_yes = "YyДд";  //строка с положительными символами, объект тот же
	const char* valid_no = "NnНн";   //строка с отрицательными символами, объект тот же

	if (strchr(valid, symbol) == nullptr) //если символ не совпадает, strchr - смотрит на первый используемый символ в строке
		throw runtime_error("Ошибка: некорректный ввод данных!"); //тогда выбрасываем ошибку о неправильном вводе данных 

	else if (strchr(valid_yes, symbol) != nullptr) { //если пользователь хочет добавить в файл данные
		system("cls");
		clog << "Для точности нужно указать полное имя файла!" << endl << endl;
		create_file();
	} //то вызываем функцию create_file()
	else if (strchr(valid_no, symbol) != nullptr) cout << "Тогда файл " << name << " будет пустым!" << endl;
}

void File_manager::rename_directory() { //сеттер переименования папки
	string p_name; //p_name -> path_name
	cout << "Введите старое полное имя папки (от корневого каталога): ";
	getline(cin, p_name);

	string np_name; //np_name -> new_path_name
	cout << "Введите новое имя папки (только папки): ";
	getline(cin, np_name);

	string path; //объект, где будет находиться путь папки (без названия папки)
	path += p_name; //конкатенация строк (в путь добавляем старый путь) -> альтернатива strcpy_s() и преобразования const_cast<char*>
	const char* last_pos = strrchr(path.c_str(), '\\'); //находим с конца символ, присваиваем в переменную
	if (last_pos != nullptr) { //если не пустая переменная
		size_t path_len = last_pos - path.c_str() + 1; // + 1 - для нуль-терминатора
		path[path_len] = '\0';
	} //то в переменную path_len (типа данных size_t) присваиваем путь до last_pos, а после него - удаляем всё до конца

	//копируем в полный путь папки всё "полезное" содержимое
	string full_name;
	full_name += path;
	full_name += np_name;

	//процесс переименования
	if (rename(p_name.c_str(), full_name.c_str())) throw runtime_error("Ошибка: невозможно переименовать папку!"); //rename() - перемиенование
	//c_str() - преобразование из string в const char*
	else {
		path = full_name; //присваиваем полное новое имя к полю path
		cout << "Папка " << p_name << " успешно переименована на " << np_name << " !" << endl;
	}
}

void File_manager::copy_directory(const string source, const string destination) { //сеттер копирования папки
	//в одну строку - использование std::filesystem -> функция copy() 
	//и FS::copy_options::recursive - копируются все данные папки по порядку
	FS::copy(source, destination, FS::copy_options::recursive);
	cout << "Копирование прошло успешно!" << endl;
	cout << "Папка " << source << " была скопирована в " << destination << endl;
}

void File_manager::move_directory() { //сеттер перемещения парки
	string name;
	cout << "Введите полное имя папки (от корневого каталога): ";
	getline(cin, name);

	string name_directory;
	const char* last_pos = strrchr(name.c_str(), '\\'); //находим первый с конца нужный символ, присваиваем функцию в переменную
	if (last_pos != nullptr) name_directory += last_pos + 1;
	else name_directory += name;

	string new_path;
	cout << "Введите новый путь, где будет храниться папка: ";
	getline(cin, new_path);

	string full_name;
	if (new_path[0] != '\0') {
		full_name += new_path;
		size_t len = strlen(full_name.c_str());
		if (full_name[len - 1] != '\\') full_name += '\\';
		full_name += name_directory;
	}
	else full_name += name_directory;

	//проверяем
	if (rename(name.c_str(), full_name.c_str())) throw runtime_error("Ошибка: Не удалось переместить папку!");
	else {
		path = full_name;
		cout << "Папка " << name << " успешно перемещена!" << endl;
	}
}

void File_manager::find_directory() { //сеттер поиска папки (в целом также, что и с find_file())
	string name;
	cout << "Введите полное имя папки (от корневого каталога): ";
	getline(cin, name);
	//выбрасываем ошибку, если ввод не был реализован
	if (strlen(name.c_str()) == 0) throw runtime_error("Ошибка: не было введено ни одного символа!");

	string _nfid = name + "\\*.*"; //полное имя папки + поиск нужного файла (+ маска, _nfid -> name_file_in_directory)
	_finddata_t* files_info = new _finddata_t{}; //_finddata_t -> динамический объект структуры для хранения данных о файлах
	intptr_t handle = _findfirst(_nfid.c_str(), files_info); //начало поиска, intptr_t - объект типа typedef __int64
	intptr_t may_we_work = handle; //для проверки закончились ли найденные файлы
	size_t count_files = 0, count_dirs = 0; //счётчик количества найденных файлов и папок

	if (may_we_work == EOF) { //если нету папки (или отсутствуют в ней файлы)
		delete files_info;
		throw runtime_error("Ошибка: Директория отсутствует!");
	} //то удаляем объект files_info и выбрасываем ошибку

	while (may_we_work != EOF) { //EOF - дефайн, который превращается в -1 (находится в stdio.h)
		if (strcmp(files_info->name, ".") != 0 && strcmp(files_info->name, "..") != 0) { //если происходит поиск файлов и папок
			string full_path = name + "\\" + files_info->name;
			if (FS::is_directory(full_path)) { //fs::is_directory() -> проверка папка или нет (использование std::filesystem - C++17 и выше)
				count_dirs++;  //увеличиваем количество найденных папок, если нашли
				cout << "Найдена папка " << files_info->name << endl; //выводим данные о папке
			}
			else {
				count_files++; //увеличиваем количество найденных файлов, если нашли
				cout << "найден " << files_info->name << " с размером " << files_info->size << " байт " << endl; //выводим данные о файле
			}
		} //strcmp() - сравнение двух строк
		may_we_work = _findnext(handle, files_info); //продолжаем искать
	}

	cout << "Всего в папке " << name << " было найдено " << count_files << " файлов и " << count_dirs << " папок!" << endl;

	_findclose(handle); //закрываем доступ
	delete files_info; //обязательно (для работы с динамической памятью): удаляем данные внутри переменной
}

void File_manager::delete_directory() { //сеттер удаления папки
	string name;
	cout << "Введите полное имя папки (от корневого каталога): ";
	getline(cin, name);

	FS::remove_all(name); //FS::remove_all() - удаляет папку со всем содержимым (std::filesystem C++17 и выше)
	cout << "Папка " << name << " успешно удалена!" << endl;
}

ostream& operator<<(ostream& out, const File_manager object) { //перегрузка оператора вывода
	out << object.path << endl; //доступ к оператору вывода для полей класса File_manager
	return out;
}

istream& operator>>(istream& in, File_manager object) { //перегрузка оператора ввода
	in >> object.path; //доступ к оператору ввода для полей класса File_manager
	return in;
}

int set_color(int color) { //функция изменения цвета при выводе на экран данных
	HANDLE h_сonsole{}; //объект типа typedef void* (в данном случае нужен для хранения цвета)
	h_сonsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(h_сonsole, color);
	return color; //возвращаем цвет (объект типа данных int)
}
