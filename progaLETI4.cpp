// progaLETI4.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <cstring>
#include <cctype> 
#include <fstream>

using namespace std;


//1. нормализация текста 
void normalizeText(char text[]) {
	char result[1000] = "";
	int i = 0, j = 0;
	bool inWord = false;

	while (text[i] != '\0') {
		if (isalnum((unsigned char)text[i])) {
			result[j] = tolower((unsigned char)text[i]); 
			j++;
			inWord = true;
		}
		else if (text[i] == ' ') {
			if (inWord) {
				result[j] = ' ';
				j++;
				inWord = false;
			}
		}
		else if (text[i] == '.') {
			if (inWord) {
				result[j] = '.';
				j++;
			}
			break;
		}
		i++;
	}
	result[j] = '\0';

	for (int k = 0; k <= j; k++) {
		text[k] = result[k];
	}
}

// 2. Разделение на слова 
int splitWords(char text[], char words[][11]) {
	int wordCount = 0;
	int i = 0;
	int wordIndex = 0;

	for (int w = 0; w < 50; w++) {
		words[w][0] = '\0';
	}
	while (text[i] != '\0' && wordCount < 50) {
		if (text[i] == ' ') {
			i++;
			continue;
		}
		if (text[i] == '.') {
			break;
		}

		wordIndex = 0;
		while (text[i] != ' ' && text[i] != '.' && text[i] != '\0' && wordIndex < 10 && i < 1000) {
			words[wordCount][wordIndex] = text[i];
			wordIndex++;
			i++;
		}

		words[wordCount][wordIndex] = '\0';

		if (wordIndex > 0) {
			wordCount++;
		}
	}
	return wordCount;
}
//3.1 Слова в обратном порядке 
void printReverceOrder(char words[][11], int wordCount) {
	cout << "\n3. Слова в обратном порядке:\n";
	for (int i = wordCount - 1; i >= 0; i--) {
		int j = 0;
		while (words[i][j] != '\0') {
			cout << words[i][j];
			j++;
		}
		cout << " ";
	}
	cout << endl;
}	
//4 Длина каждого слова
void printWordLengths(char words[][11], int wordCount) {
	cout << "\n4. Длина каждого слова:\n";
	for (int i = 0; i < wordCount; i++) {
		int length = 0;
		while (words[i][length] != '\0') length++;
		int j = 0;
		while (words[i][j] != '\0') {
			cout << words[i][j];
			j++;
		}
		cout << ": " << length << " символов\n";
	}
}
//5.1 Линейный поиск
void linearSearch(char text[], char pattern[]) {
	int textLen = 0;
	int patternLen = 0;
	while (text[textLen] != '\0') textLen++;
	while (pattern[patternLen] != '\0') patternLen++;

	if (patternLen == 0 || textLen == 0) {
		cout << "Ошибка: пустая строка\n";
		return;
	}
	cout << "\n5.1 Линейный посик подстроки\"" << pattern << "\":\n";
	cout << "Найдено на позициях: ";

	bool found = false;
	for (int i = 0; i <= textLen - patternLen; i++) {
		bool match = true;
		for (int j = 0; j < patternLen; j++) {
			if (text[i + j] != pattern[j]) {
				match = false;
				break;
			}
		}
		if (match) {
			cout << i << " ";
			found = true;
		}
	}
	if (!found) cout << "не найдено";
	cout << endl;
}

void computerLps(char pattern[], int lps[]) {
	int len = 0;
	int i = 1;
	lps[0] = 0;

	int patternLen = 0;
	while (pattern[patternLen] != '\0') patternLen++;
	while (i < patternLen) {
		if (pattern[i] == pattern[len]) {
			len++;
			lps[i] = len;
			i++;
		}
		else {
			if (len != 0) {
				len = lps[len - 1];
			}
			else {
				lps[i] = 0;
				i++;
			}
		}
	}
}
// 5.2 Алгоритм КМП 
void KMPSearch(char text[], char pattern[]) {
	int textLen = 0, patternLen = 0;
	while (text[textLen] != '\0') textLen++;
	while (pattern[patternLen] != '\0') patternLen++;

	if (patternLen == 0 || textLen == 0) {
		cout << "Ошибка: пустая строка\n";
		return;
	}
	int lps[11];

	computerLps(pattern, lps);

	cout << "\n5.2 Алгоритм КМП для подстроки \"" << pattern << "\":\n";
	cout << "Найдено на позициях: ";

	int i = 0;
	int j = 0;
	bool found = false;

	while (i < textLen) {
		if (pattern[j] == text[i]) {
			i++;
			j++;
		}
		if (j == patternLen) {
			cout << i - j << " ";
			found = true;
			j = lps[j - 1];
		}
		else if (i < textLen && pattern[j] != text[i]) {
			if (j != 0) {
				j = lps[j - 1];
			}
			else {
				i++;
			}
		}
	}
	if (!found) cout << "не найдено";
	cout << endl;
}

			
int main() {
	setlocale(LC_ALL, "RU");
	char text[1000];
	char choice;

	cout << "===== ЛАБОРАТОРНАЯ РАБОТА 4 =====\n";

	cout << "Выберите способ ввода (1 - клавиатура, 2 - файл): ";
	cin >> choice;
	cin.ignore();


	if (choice == '1') {
		cout << "Введите текст (закончите точкой):\n";
		cout << "Пример: hello world 123 test.\n";
		cout << "Ввод: ";

		int i = 0;
		char ch;
		while (i < 999) {
			ch = cin.get();
			text[i] = ch;
			i++;
			if (ch == '.') break;
		}
		text[i] = '\0';
		cin.ignore();
	}

	else {
		char fileName[100];
		cout << "Введите имя файла: ";
		cin >> fileName;
		cin.ignore();

		ifstream file(fileName);
		if (!file.is_open()) {
			cout << "Ошибка открытия файла!\n";
			return 1;
		}
		int i = 0;
		char ch;
		while (i < 999 && file.get(ch)) {
			text[i] = ch;
			i++;
			if (ch == '.') break;
		}
		text[i] = '\0';
		file.close();
	}


	cout << "\n1. Исходный текст: " << text << endl;

	normalizeText(text);

	cout << "\n2. После нормализации: " << text << endl;

	char words[50][11];
	int wordCount = splitWords(text, words);

	if (wordCount == 0) {
		cout << "Ошибка: не найдено слов в тексте\n";
		cout << "Используйте только латинские буквы и цифры\n";
		return 1;
	}

	printReverceOrder(words, wordCount);
	printWordLengths(words, wordCount);

	char pattern[11];
	cout << "\nВведите подстроку для поиска: ";
	cin >> pattern;

	linearSearch(text, pattern);
	KMPSearch(text, pattern);
	return 0;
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
