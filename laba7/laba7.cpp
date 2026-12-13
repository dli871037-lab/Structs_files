/******************************
 * Автор:   Ли Даниил         *
 * Задание: Структуры и файлы *
 * Вариант: 3                 *
 *****************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

// Одна запись файла: author;title;year;quantity;price
struct Book {
  string authorSurname;
  string title;
  int publicationYear;
  int quantity;
  double price;
};

// Делит строку по ';'
vector<string> splitFields(const string& line) {
  vector<string> fieldList;
  istringstream parser(line);
  string field;

  while (getline(parser, field, ';')) {
    fieldList.push_back(field);
  }
  return fieldList;
}

// Разбирает одну строку в запись Book
bool parseBook(const string& line, Book& book) {
  vector<string> fieldList = splitFields(line);

  if (static_cast<int>(fieldList.size()) != 5) {
    return false;
  }
  istringstream parser(fieldList[2] + " " + fieldList[3] + " " + fieldList[4]);
  
  if (!(parser >> book.publicationYear >> book.quantity >> book.price)) {
    return false;
  }
  book.authorSurname = fieldList[0];
  book.title = fieldList[1];
  return true;
}

// Читает весь файл; при ошибке печатает её и возвращает false
bool readBookList(const string& inputPath, vector<Book>& bookList) {
  ifstream input(inputPath);

  if (!input) {
    cout << "ERROR open\n";
    return false;
  }
  string line;

  while (getline(input, line)) {
    Book book{};
    if (!parseBook(line, book)) {
      cout << "ERROR line\n";
      return false;
    }
    bookList.push_back(book);
  }
  return true;
}

// Одна запись в том же формате, что и во входном файле
string formatBookLine(const Book& book) {
  ostringstream formatter;

  formatter << book.authorSurname << ";" << book.title << ";"
            << book.publicationYear << ";" << book.quantity << ";"
            << fixed << setprecision(2) << book.price;
  return formatter.str();
}

int main() {
  // --- Блок ввода ---
  string inputPath;
  string outputPath;
  string authorSurname;
  cout << "Input file path: ";
  getline(cin, inputPath);
  cout << "Output file path: ";
  getline(cin, outputPath);
  cout << "Author surname: ";
  getline(cin, authorSurname);
  vector<Book> bookList;
  
  if (!readBookList(inputPath, bookList)) {
    return 1;
  }

  // --- Блок расчёта: выборка автора и итоги за один проход ---
  vector<int> selectedIndexList;
  int totalCopies = 0;
  double totalCost = 0.0;
  int oldestBookIndex = -1;
  const int bookCount = static_cast<int>(bookList.size());

  for (int bookIndex = 0; bookIndex < bookCount; ++bookIndex) {
    const Book& book = bookList[bookIndex];

    if (book.authorSurname == authorSurname) {
      selectedIndexList.push_back(bookIndex);
      totalCopies += book.quantity;
      totalCost += book.quantity * book.price;
    }
    // Строгое "<" сохраняет первую запись при равенстве годов
    if (oldestBookIndex == -1 || book.publicationYear < bookList[oldestBookIndex].publicationYear) {
      oldestBookIndex = bookIndex;
    }
  }

  // --- Блок вывода: отчёт собираем один раз для экрана и файла ---
  ostringstream report;
  int selectionCount = static_cast<int>(selectedIndexList.size());

  report << "Author query: " << authorSurname << "\n";
  report << "Selected books (author;title;year;quantity;price):\n";

  if (selectionCount == 0) {
    report << "EMPTY\n";
  }
  for (int selectionIndex = 0; selectionIndex < selectionCount; ++selectionIndex) {
    report << selectionIndex + 1 << ". "
           << formatBookLine(bookList[selectedIndexList[selectionIndex]]) << "\n";
  }
  report << "Selected book count: " << selectionCount << "\n";
  report << "Total copies: " << totalCopies << "\n";
  report << "Total cost: " << fixed << setprecision(2) << totalCost << "\n";
  report << "Oldest book: ";
  
  if (oldestBookIndex == -1) {
    report << "NONE\n";
  } else {
    report << formatBookLine(bookList[oldestBookIndex]) << "\n";
  }
  ofstream output(outputPath);

  if (!output) {
    cout << "ERROR output\n";
    return 1;
  }
  output << report.str();
  cout << report.str();
  return 0;
}
