#include <iostream>
#include <memory>
#include <string>
#include <windows.h>
#include <io.h>     
#include <fcntl.h> 
#include <vector>
#include <random>

// Имитация системного ресурса (например, открытого файла или HANDLE)
class SystemResource {
public:
    std::wstring name;
    SystemResource(std::wstring n) : name(n) {
        std::wcout << L"[+] Ресурс '" << name << L"' создан (выделена память)." << std::endl;
    }
    ~SystemResource() {
        std::wcout << L"[-] Ресурс '" << name << L"' уничтожен (память освобождена)." << std::endl;
    }
};

// Имитация функции закрытия системного HANDLE
void CloseMockHandle(HANDLE h) {
    std::wcout << L"[*] Системный вызов: закрытие дескриптора " << h << std::endl;
}

void ProcessData(std::unique_ptr<std::vector<int>>data) {
    std::random_device rand;
    std::mt19937 gen(rand());
    std::uniform_int_distribution<> dist(1, 1000000);
    for (int i = 0; i < 5; i++) {
        data->push_back(dist(gen));
    }
    std::wcout << L"Вектор: ";
    for (int num : *data) {
        std::wcout << num << L" ";
    }
    std::wcout << std::endl;
}

int main() {
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::wcout << L"Управление памятью и умные указатели" << std::endl << std::endl;

    std::wcout << L"Процесс дата" << std::endl;
    std::unique_ptr<std::vector<int>> vecPtr = std::make_unique<std::vector<int>>();
    vecPtr->push_back(1234);
    vecPtr->push_back(6767);
    ProcessData(std::move(vecPtr));
    if (vecPtr == nullptr) {
        std::wcout << L"vecPtr стал nullptr" << std::endl;
    }
    std::wcout << L"конец процесс даты\n" << std::endl;
    // ========================================================
    // РУЧНОЕ УПРАВЛЕНИЕ
    // ========================================================
    // Вам нужно:
    // 1) Выделить память под массив из 3-х целых чисел с помощью new int[3]
    // 2) Заполнить его числами 10, 20, 30
    // 3) Вывести элементы массива через std::wcout
    // 4) Освободить память с помощью delete[]
    // Напишите код здесь:

    int* arr = new int[3];
    arr[0] = 10;
    arr[1] = 20;
    arr[2] = 30;
    std::wcout << L"Элементы массива: ";
    for (int i = 0; i < 3; i++)
    {
        std::wcout << arr[i] << L"  ";
    }
    std::wcout << std::endl;
    delete[] arr;

    std::wcout << L"\n Конец блока 1 \n" << std::endl;

    // ========================================================
    // ЭКСКЛЮЗИВНОЕ ВЛАДЕНИЕ (std::unique_ptr)
    // ========================================================
    // Вам нужно:
    // 1) Создать std::unique_ptr<SystemResource> с именем ptr1, 
    //    инициализировав его через std::make_unique<SystemResource>(L"UniqueResource")
    // 2) Вывести имя ресурса через ptr1->name
    // 3) Попытаться скопировать ptr1 в ptr2 (Напишите этот код, но закомментируйте его, 
    //    так как компилятор выдаст ошибку. Это доказывает эксклюзивность).
    // 4) Передать владение другой переменной ptr2 с помощью std::move(ptr1)
    // 5) Проверить, что ptr1 теперь пустой (ptr1 == nullptr), а ptr2->name работает.
    // Напишите код здесь:

    std::unique_ptr<SystemResource> ptr1 = std::make_unique<SystemResource>(L"UniqueResource");
    std::wcout << L"имя ресурса: " << ptr1->name << std::endl;
    //std::unique_ptr<SystemResource> ptr2 = prt1;
    std::unique_ptr<SystemResource> ptr2 = std::move(ptr1);
    if (ptr1 == nullptr) {
        std::wcout << L"ptr1 теперь пустой. " << std::endl;
    }
    if (ptr2 != nullptr) {
        std::wcout << L"ptr2: " << ptr2->name << std::endl;
    }
    std::wcout << L"\n Конец блока 2 \n" << std::endl;

    // ========================================================
    // СОВМЕСТНОЕ ВЛАДЕНИЕ (std::shared_ptr)
    // ========================================================
    // Вам нужно:
    // 1) Создать std::shared_ptr<SystemResource> с именем shared1, 
    //    инициализировав его через std::make_shared<SystemResource>(L"SharedResource")
    // 2) Вывести текущий счётчик ссылок: shared1.use_count() (должен быть 1)
    // 3) Создать shared2, присвоив ему shared1 (shared2 = shared1)
    // 4) Снова вывести счётчик ссылок shared1.use_count() (должен стать 2)
    // 5) Вывести имя ресурса через shared2->name
    // Напишите код здесь:

    std::shared_ptr<SystemResource> shared1 = std::make_shared<SystemResource>(L"SharedResource");
    std::wcout << L"счетчик ссылое: " << shared1.use_count() << std::endl;
    std::shared_ptr<SystemResource> shared2 = shared1;
    std::wcout << L"счетчик ссылое: " << shared1.use_count() << std::endl;
    std::wcout << L"имя ресурса: " << shared2->name << std::endl;

    std::wcout << L"\n Конец блока 3 \n" << std::endl;

    // ========================================================
    // КАСТОМНЫЙ УДАЛИТЕЛЬ
    // ========================================================
    // Умные указатели могут управлять не только памятью, но и HANDLE.
    // Вам нужно:
    // 1) Объявить переменную HANDLE mockHandle = (HANDLE)0x1234;
    // 2) Создать std::unique_ptr, который управляет этим HANDLE.
    //    Тип указателя должен быть: std::unique_ptr<HANDLE, decltype(&CloseMockHandle)>
    // 3) Инициализировать его так: 
    //    std::unique_ptr<HANDLE, decltype(&CloseMockHandle)> handlePtr(&mockHandle, CloseMockHandle);
    //    (Обратите внимание: что происходит передача адреса переменной и имя функции-удалителя)
    // 4) Вывести сообщение, что ресурс используется.
    // (Когда handlePtr выйдет из области видимости в конце main(), он автоматически 
    //  вызовет CloseMockHandle, имитируя безопасное закрытие ресурса ОС).
    // Напишите код здесь:

    HANDLE mockHandle = (HANDLE)0x1234;
    std::unique_ptr<HANDLE, decltype(&CloseMockHandle)> handlePtr(&mockHandle, CloseMockHandle);
    std::wcout << L"Ресурс HANDLE используется: " << *handlePtr << std::endl;

    std::wcout << L"\n Конец функции main. Проверка автоматического освобождения" << std::endl;
    // Здесь должны сработать деструкторы оставшихся в живых умных указателей

    std::wcout << L"\nПрограмма завершена. Нажмите Enter для выхода..." << std::endl;
    std::wcin.get();
    return 0;
}