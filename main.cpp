//main.cpp
#include "File_manager.h" //подключаем наш код с полной реализацией класса File_manager
//#include <locale.h>

int main() { //основная функция всей программы
    //setlocale(LC_ALL, "rus");
    SetConsoleCP(1251); //выставляем кодировку на ввод данных (1251 - кириллица)
    SetConsoleOutputCP(1251); //выставляет кодировку на вывод данных (1251 - кириллица)
    SetConsoleTitleA("~THE FILE MANAGER~"); //слева сверху у окна программы будет название, которое задано в данной функции
    srand(static_cast<unsigned int>(time(nullptr))); //инициализация srand (для функции rand)

    Sleep(350); //задержка (единица измерения -  м/с (милисекунды))
    set_color(11);
    cout << R"(
    ===  *   ||      ||====       ||\\      //||     //\\     ||\\   ||     //\\     //====   ||====  //====\\
  //=== |||  ||      ||____       || \\    // ||    //  \\    || \\  ||    //  \\    ||       ||____  ||____//
 //==== |||  ||      ||           ||  \\  //  ||   //====\\   ||  \\ ||   //====\\   || --\\  ||      ||    \\
//      |||  ||____  ||====       ||   \\//   ||  //      \\  ||   \\||  //      \\  \\===//  ||====  ||     \\
)" << endl << endl << endl; //вывод в виде букв (псевдографика, для красоты) , используются знаки / \ | = _ - *

    set_color(7);
    Sleep(1500);
    cout << "\t\t\t";
    system("pause"); //команда - выводит сообщение "Для продолжения нажмите любую клавишу..." и после нажатия программа продолжает действовать
    system("cls"); //команда - очищает консоль полностью
    Sleep(100);
    cout << "\n Загрузка..." << endl;
    Sleep(2500);
    system("cls");
    cout << endl;

    File_manager object; //объект нашего класса File_manager
    bool flag = false; //флаг для выхода из программы (по умолчанию - false)

    try { //весь блок программы помещаем в конструкцию try-catch для нахождения ошибок и каких-либо неправильных действий
        do {
            set_color(11);
            cout << "\t\t\t ПРИВЕТСТВУЮ ВАС!" << endl << endl;
            set_color(7);
            char symbol;
            cout << "Выберите категорию: " << endl;
            set_color(6);
            cout << " - работа с файлом -> 1" << endl;
            cout << " - работа с папкой -> 2" << endl;
            cout << " - выход из программы -> 3" << endl;
            set_color(11);
            cout << "Ввод: "; cin >> symbol;
            set_color(7);
            cin.ignore(MAX_PATH, '\n');

            const char* valid = "123"; //для strchr()
            if (strchr(valid, symbol) == nullptr) {
                set_color(4);
                cerr << "Ошибка: Некорректный ввод данных!" << endl;
                set_color(7);
                continue; //переход к началу цикла
            }
            else if (symbol == '1') { //если пользователь хочет работать с файлом
                system("cls");
                cout << endl;
                char smb_file; //символ для выбора работы с файлом
                cout << "Выберите категорию для работы с файлом: " << endl;
                set_color(6);
                cout << " - создание файла -> 1" << endl;
                cout << " - переименование файла -> 2" << endl;
                cout << " - копирование файла -> 3" << endl;
                cout << " - перемещение файла -> 4" << endl;
                cout << " - поиск файла -> 5" << endl;
                cout << " - удаление файла -> 6" << endl;
                set_color(11);
                cout << "Ввод: "; cin >> smb_file;
                set_color(7);
                cin.ignore(MAX_PATH, '\n');
                
                const char* valid_file = "123456";
                if (strchr(valid_file, smb_file) == nullptr) {
                    set_color(4);
                    cerr << "Ошибка: Некорректный ввод данных!" << endl;
                    set_color(7);
                    continue;
                }

                switch (smb_file) {
                case '1': { //создание файла
                    system("cls");
                    object.create_file();
                    break;
                }
                case '2': { //переименование файла
                    system("cls");
                    object.rename_file();
                    break;
                }
                case '3': { //копирование файла
                    system("cls");
                    string src, dest;
                    cout << "Какой файл будем копировать? (полное имя, от корневого каталога): ";
                    getline(cin, src);
                    cout << "Куда будем копировать? (полное имя, от корневого каталога): ";
                    getline(cin, dest);
                    object.copy_file(src, dest); //для copy_file() нужны аргументы
                    break;
                }
                case '4': { //перемещение файла
                    system("cls");
                    object.move_file();
                    break;
                }
                case '5': { //поиск файла
                    system("cls");
                    object.find_file();
                    break;
                }
                case '6': { //удаление файла
                    system("cls");
                    object.delete_file();
                    break;
                }
                }
                    
            }
            else if (symbol == '2') { //если пользователь хочет работать с папкой
                system("cls");
                cout << endl;
                char smb_directory; //символ для выбора работы с папкой
                cout << "Выберите категорию для работы с папкой: " << endl;
                set_color(6);
                cout << " - создание папки -> 1" << endl;
                cout << " - переименование папки -> 2" << endl;
                cout << " - копирование папки -> 3" << endl;
                cout << " - перемещение папки -> 4" << endl;
                cout << " - поиск папки -> 5" << endl;
                cout << " - удаление папки -> 6" << endl;
                set_color(11);
                cout << "Ввод: "; cin >> smb_directory;
                set_color(7);
                cin.ignore(MAX_PATH, '\n');
                
                const char* valid_directory = "123456";
                if (strchr(valid_directory, smb_directory) == nullptr) {
                    set_color(4);
                    cerr << "Ошибка: Некорректный ввод данных!" << endl;
                    set_color(7);
                    continue;
                }

                switch (smb_directory) {
                case '1': { //создание папки
                    system("cls");
                    object.create_directory();
                    break;
                }
                case '2': { //переименование папки
                    system("cls");
                    object.rename_directory();
                    break;
                }
                case '3': { //копирование папки
                    system("cls");
                    string src, dest;
                    cout << "Какую папку будем копировать? (полное имя, от корневого каталога): ";
                    getline(cin, src);
                    cout << "Куда будем копировать? (полное имя, от корневого каталога): ";
                    getline(cin, dest);
                    object.copy_directory(src, dest); //для copy_directory() нужны аргументы
                    break;
                }
                case '4': { //перемещение папки
                    system("cls");
                    object.move_directory();
                    break;
                }
                case '5': { //поиск папки
                    system("cls");
                    object.find_directory();
                    break;
                }
                case '6': { //удаление папки
                    system("cls");
                    object.delete_directory();
                    break;
                }
                }
            }
            else if (symbol == '3') { //если пользователь хочет выйти
                flag = true;
                set_color(11);
                cout << "\nЗавершение программы..." << endl;
                set_color(7);
                Sleep(1500);
                system("cls");
                break;
            }
            set_color(11);
            cout << "\nНажмите на любую клавишу для продолжения..." << endl;
            set_color(7);
            _getch();
            system("cls");
        } while (flag != true); 
        //программа будет работать до тех пор, пока флаг не будет равен true - то есть пока пользователь не хочет выйти из программы
    }
    catch (exception& exp) {
        set_color(4);
        cerr << exp.what() << endl; //what() - подробно об ошибке, что произошло
        set_color(11);
        cout << "\nНажмите на любую клавишу для продолжения..." << endl;
        set_color(7);
        _getch();
        return 1; //возвращает ошибку (1 - true)
    }

    return 0; //возвращает 0 (программа сработала без ошибок)

}

/*памятка:
        ios_base::out (ios::out)  - открытие файла на запись, существующий файл будет перезаписан, если файла нет он будет создан, курсор уставливается в начало
        ios::in - открытие на чтение, если файла не существует будет ошибка, курсор уставливается в начало файла
        ios::ate - открытие файла, установка курсора в конец файла
        ios::app - открытие файла на дозапись, существующий файл будет дозаписан, если файла нет файл будет создан
        ios::trunc - удаление содержимого файла
        ios::_Noreplace - не заменять существующий файл, а выдать ошибку
        ios::_Nocreate - не создавать файл если его нет, а выдать ошибку
        ios::binary - открытие файла в двоичном режиме

памятка по цветам:
      0 — черный
      1 — синий
      2 — зеленый
      3 — голубой
      4 — красный
      5 — лиловый
      6 — желтый
      7 — белый
      8 — серый
      9 — свело-синий
      10 — светло-зеленый
      11 — светло-голубой
      12 — светло-красный
      13 — светло-желтый
      14 — ярко-белый

*/

/* Важно: данная программа только для платформы Windows (используются:
 - Windows.h - библиотека и их функции;
 - cstdlib (stdlib.h) - библиотека с функцией внутри system() - только для командной строки (для Windows);
 - при вводе корневые каталоги - всегда C:/D:/E: и т.д. (такая форма корневого каталога только в Windows))
*/

/*данный код был написан мною самостоятельно ПОЛНОСТЬЮ, без нейросетей и каких-либо других источников
также использовал подсказки, в основном, только для реализации функций и методов класса File_manager
В крайних случаях использовал нейросеть ТОЛЬКО ДЛЯ ПРОВЕРКИ ФУНКЦИИ ИЛИ ПОМОЩИ В РЕАЛИЗАЦИИ, если уж было очень трудно
смешанный C и C++ - стиль, использовал в основном snake style

ЭТОТ ПРОЕКТ БЫЛ СОЗДАН СПЕЦИАЛЬНО ДЛЯ УЧЕБНОГО ЗАДАНИЯ!!!

все требования были выполнены! Завершаю свою работу!
*/
