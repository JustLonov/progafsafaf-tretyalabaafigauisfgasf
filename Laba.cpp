#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <limits>
#include <cctype>
#include <iomanip>
#include <vector>
#include <chrono>
//Ввод через файл
int inputFile(std::string words[]) {
	std::ifstream otp("input.txt");
	if (!otp.is_open()) return -1;
	int n = 0;
	while (n < 50 && otp >> words[n]) n++;
	otp.close();
	return n;
	//!!!!!!!!!!!!!!! Хернуть проверку в мейне, что файл реально открылся !!!!!!!!!!!
}
//Ввод через клаву коку
int inputKeyboard(std::string words[]) {
	std::cout << "Введите планируемое кол-во слов: ";
	int n;
	std::cin >> n;
	if (!std::cin || n < 1 || n > 50) return 0;
	std::cout << "Введите слова (через пробел[ы]): ";
	std::string line;
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::getline(std::cin, line);
	int word = 0;
	bool space = false;
	bool hasLetter = false;
	for (int i = 0; i < line.length(); i++) {
		if (line[i] == ' ') {
			words[word] += line[i];
			if (hasLetter) space = true;
		}
		else {
			if (space) {
				word++;
				if (word >= n) return word;
				space = false;
			}
			words[word] += line[i];
			hasLetter = true;
		}
	}
	if (hasLetter) word++;
	return word;
}
//Чекалка на длинные слова
int checkforLongWords(std::string words[], int mode) {
	for (int i = 0; i < mode; i++) {
		int countt = 0;
		for (int j = 0; j < words[i].length(); j++) {if (words[i][j] != ' ') countt++;}
		if (countt > 10) {
			std::cout << "Ошибка: одно из введенных слов длиннее 10 символов!";
			return -1;
		}
	}
	return 0;
}
//Редактирование входного текста (первая заданка)
void editInpText(std::string words[], int mode) {
	//Лишние пробелы - первая заданка
	std::cout << "1: Удаление лишних пробелов: " << std::endl;;
	for (int i = 0; i < mode; i++) {
		for (int j = 1; j < words[i].length(); j++) {
			if (words[i][j] == ' ' && words[i][j - 1] == ' ') {
				words[i].erase(j, 1);
				j--;
			}
		}
	}
	for (int i = 0; i < mode; i++) std::cout << words[i];
	std::cout << std::endl;
	std::cout << "------------------------------------------------------------------------" << std::endl;
	//Лишние знаки препинания - вторая заданка
	std::cout << "2: Удаление лишних знаков препинания: " << std::endl;
	for (int i = 0; i < mode; i++) {
		int count_sym = 0;
		for (int j = 1; j < words[i].length(); j++) {
			if ((words[i][j] == ',' || words[i][j] == ':' || words[i][j] == ';' || words[i][j] == '-') && (words[i][j - 1] == ',' || words[i][j - 1] == ':' ||
				words[i][j - 1] == ';' || words[i][j - 1] == '-')) {

				words[i].erase(j, 1);
				j--;
			}
			if (words[i][j] == '.') count_sym++;
			else if (words[i][j] != '.') count_sym = 0;
			if (count_sym > 3 && words[i][j] == '.') {
				words[i].erase(j, 1);
				j--;
				count_sym--;
			}
		}
	}
	for (int i = 0; i < mode; i++) std::cout << words[i];
	std::cout << std::endl;
	std::cout << "------------------------------------------------------------------------" << std::endl;
	//Правим регистр - третья заданка
	std::cout << "3: Исправление регистра: " << std::endl;
	for (int i = 0; i < mode; i++) {
		for (int j = 0; j < words[i].length(); j++) words[i][j] = std::tolower(words[i][j]);
		words[i][0] = std::toupper(words[i][0]);
	}
	for (int i = 0; i < mode; i++) std::cout << words[i];
	std::cout << std::endl;
	std::cout << "------------------------------------------------------------------------" << std::endl;
}
//Задания на выборку слов (отдельными функциями) (вторая заданка)
//Пузырьковая сортировка
void bubbleSort(std::string words[], int mode) {
	bool swapped;
	for (int i = 0; i < mode - 1; i++) {
		swapped = false;
		for (int j = 0; j < mode - i - 1; j++) {
			if (words[j] > words[j + 1]) {
				std::swap(words[j], words[j + 1]);
				swapped = true;
			}
		}
		if (!swapped) break;
	}
}
//В обратном порядке
void outReverse(std::string words[], int mode) {
	for (int i = mode - 1; i >= 0; i--) std::cout << words[i] << " ";
}
//В алфавитном порядке
void outAlph(std::string words[], int mode) {
	bubbleSort(words, mode);
	for (int i = 0; i < mode; i++) std::cout << words[i] << " ";
}
//Без циферок
void outNoNums(std::string words[], int mode) {
	for (int i = 0; i < mode; i++) {
		bool hasNum = false;
		for (int j = 0; j < words[i].length(); j++) {
			if (words[i][j] >= '0' && words[i][j] <= '9') {
				hasNum = true;
				break;
			}
		}
		if (!hasNum) std::cout << words[i] << " ";
	}
}
//Только те слова, где есть одинаковые буквы
void outOnlyTwinLetter(std::string words[], int mode) {
	for (int i = 0; i < mode; i++) {
		bool twin = false;
		for (int j = 0; j < words[i].length() && !twin; j++) {
			if (!std::isalpha(static_cast<unsigned char>(words[i][j]))) continue;
			for (int k = j + 1; k < words[i].length(); k++) {
				if (std::tolower(static_cast<unsigned char>(words[i][j])) == std::tolower(static_cast<unsigned char>(words[i][k]))) {
					twin = true;
					break;
				}
			}
		}
		if (twin) std::cout << words[i] << " ";
	}
}
//Только те слова, где первая буква повторяется ещё раз в этом же слове
void outOnlyFirstTwinLetter(std::string words[], int mode) {
	for (int i = 0; i < mode; i++) {
		int first = 0;
		while (first < words[i].length() && !std::isalpha(static_cast<unsigned char>(words[i][first]))) first++;
		if (first == words[i].length()) continue;
		for (int j = first + 1; j < words[i].length(); j++) {
			if (std::tolower(static_cast<unsigned char>(words[i][first])) == std::tolower(static_cast<unsigned char>(words[i][j]))) {
				std::cout << words[i] << " ";
				break;
			}
		}
	}
}
//Сначала только буквы, затем только цифры, затем оба
void outLettersNumsBoth(std::string words[], int mode) {
	for (int k = 0; k < 3; k++) {
		for (int i = 0; i < mode; i++) {
			bool hasLetter = false, hasNum = false;
			for (int j = 0; j < words[i].length(); j++) {
				if (std::isalpha(static_cast<unsigned char>(words[i][j]))) hasLetter = true;
				if (words[i][j] >= '0' && words[i][j] <= '9') hasNum = true;
			}
			if (k == 0 && hasLetter && !hasNum) std::cout << words[i] << " ";
			if (k == 1 && !hasLetter && hasNum) std::cout << words[i] << " ";
			if (k == 2 && hasLetter && hasNum) std::cout << words[i] << " ";
		}
	}
}
//Задание на преобразование слов (третья заданка)
//Первая пропись
void outFirstUpper(std::string words[], int mode) {
	for (int i = 0; i < mode; i++) {
		std::string word = words[i];
		if (!word.empty()) word[0] = std::toupper(word[0]);
		std::cout << word << " ";
	}
	std::cout << std::endl;
}
//Кол-во символов в каждом слове
void outWordLength(std::string words[], int mode) {
	for (int i = 0; i < mode; i++) {
		int countt = 0;
		for (int j = 0; j < words[i].length(); j++)
			if (words[i][j] != ' ') countt++;
		std::cout << words[i] << " - " << countt << std::endl;
	}
}
//Удаление заданных символов
void outDeleteSymbols(std::string words[], int mode) {
	std::string sym;
	std::cout << "Введите символы для удаления: ";
	std::cin >> sym;
	for (int i = 0; i < mode; i++) {
		std::string word = words[i];
		for (int j = 0; j < word.length(); j++) {
			for (int k = 0; k < sym.length(); k++) {
				if (word[j] == sym[k]) {
					word.erase(j, 1);
					j--;
					break;
				}
			}
		}
		std::cout << word << " ";
	}
	std::cout << std::endl;
}
//Замена циферок на буквы
void outNumsToLetters(std::string words[], int mode) {
	for (int i = 0; i < mode; i++) {
		std::string word = words[i];
		for (int j = 0; j < word.length(); j++)
			if (word[j] >= '1' && word[j] <= '9') word[j] = 'a' + (word[j] - '1');
		std::cout << word << " ";
	}
	std::cout << std::endl;
}
//Циферки в конец слова
void outNumsToEnd(std::string words[], int mode) {
	for (int i = 0; i < mode; i++) {
		std::string word, nums;
		for (int j = 0; j < words[i].length(); j++) {
			if (words[i][j] >= '0' && words[i][j] <= '9') nums += words[i][j];
			else if (words[i][j] != ' ') word += words[i][j];
		}
		std::cout << word + nums << " ";
	}
	std::cout << std::endl;
}
//Вертикальный вывод слов
void outVertical(std::string words[], int mode) {
	for (int i = 0; i < mode; i++) {
		for (int j = 0; j < words[i].length(); j++)
			if (words[i][j] != ' ') std::cout << words[i][j] << std::endl;
		std::cout << std::endl;
	}
}
//Вывод в колонки
void outColumns(std::string words[], int mode) {
	std::string words_copy[50];
	int max_len = 0;
	int columns = 2;
	if (mode > 10) columns = 3;
	for (int i = 0; i < mode; i++) {
		for (int j = 0; j < words[i].length(); j++)
			if (words[i][j] != ' ') words_copy[i] += words[i][j];
		if (words_copy[i].length() > max_len) max_len = words_copy[i].length();
	}
	for (int i = 0; i < mode; i++) {
		std::cout << std::right << std::setw(max_len + 3) << words_copy[i];
		if ((i + 1) % columns == 0) std::cout << std::endl;
	}
	std::cout << std::endl;
}
//Алгоритмы поиска подстроки (четвертая заданка)
//Линейка
void naiveSearch(const std::string& text, const std::string& pat, std::vector<int>* pos = nullptr) {
	int n = (int)text.length(), m = (int)pat.length();
	if (m == 0 || m > n) return;
	for (int i = 0; i <= n - m; i++) {
		int j = 0;
		while (j < m && text[i + j] == pat[j]) j++;
		if (j == m) {
			if (pos) pos->push_back(i);
			else std::cout << i << " ";
		}
	}
}
//КМП
void KMPSearch(const std::string& text, const std::string& pat, std::vector<int>* pos = nullptr) {
	int n = (int)text.length(), m = (int)pat.length();
	if (m == 0 || m > n) return;
	//Заполняем лпс
	std::vector<int> lps(m, 0);
	int len = 0;
	for (int i = 1; i < m; i++) {
		while (len > 0 && pat[i] != pat[len]) len = lps[len - 1];
		if (pat[i] == pat[len]) len++;
		lps[i] = len;
	}
	//Сам поиск
	int j = 0;
	for (int i = 0; i < n; i++) {
		while (j > 0 && text[i] != pat[j]) j = lps[j - 1];
		if (text[i] == pat[j]) j++;
		if (j == m) {
			if (pos) pos->push_back(i - m + 1);
			else std::cout << i - m + 1 << " ";
			j = lps[j - 1];
		}
	}
}
//Бойер-Мур
void boyerMooreSearch(const std::string& text, const std::string& pat, std::vector<int>* pos = nullptr) {
	int n = (int)text.length(), m = (int)pat.length();
	if (m == 0 || m > n) return;
	//Заполняем таблицу плохих символов
	int badChar[256];
	for (int i = 0; i < 256; i++) badChar[i] = -1;
	for (int i = 0; i < m; i++) badChar[(unsigned char)pat[i]] = i;
	//Сам поиск
	int s = 0;
	while (s <= n - m) {
		int j = m - 1;
		while (j >= 0 && pat[j] == text[s + j]) j--;
		if (j < 0) {
			if (pos) pos->push_back(s);
			else std::cout << s << " ";
			s++;
		}
		else {
			int shift = j - badChar[(unsigned char)text[s + j]];
			if (shift < 1) shift = 1;
			s += shift;
		}
	}
}
//Удаление дубликатов
void deleteDuplicates(std::string words[], int& mode) {
	editInpText(words, mode);
	bubbleSort(words, mode);
	int k = 0;
	for (int i = 0; i < mode; i++) {
		if (k > 0 && words[i] == words[k - 1]) continue;
		words[k++] = words[i];
	}
	for (int i = k; i < mode; i++) words[i].clear();
	mode = k;
	for (int i = 0; i < mode; i++) std::cout << words[i] << " ";
	std::cout << std::endl;
}
using SearchFunc = void (*)(const std::string&, const std::string&, std::vector<int>*);
//Замерка
double measureTime(SearchFunc search, const std::string& text, const std::string& pat,
	int repeats, std::vector<int>& pos) {
	pos.clear();
	if (repeats <= 0) return 0;
	//Пробный запуск заранее выделяет память для индексов
	search(text, pat, &pos);
	auto start = std::chrono::steady_clock::now();
	for (int i = 0; i < repeats; i++) {
		pos.clear();
		search(text, pat, &pos);
	}
	auto finish = std::chrono::steady_clock::now();
	return std::chrono::duration<double, std::nano>(finish - start).count() / repeats;
}
//Мейн
int main() {
	std::string raw[50], words[50], words_copy[50];
	std::string text, pat;
	int n = 0, mode = 0;
	const char* line = "------------------------------------------------------------";
	//1. Ввод последовательности
	std::cout << "1. Ввод последовательности\n";
	std::cout << "Выберите способ ввода (0 - с клавиатуры | 1 - файлом): ";
	if (!(std::cin >> n) || (n != 0 && n != 1)) {
		std::cout << "Ошибка: неверный способ ввода!\n";
		return 1;
	}
	int count = (n == 0) ? inputKeyboard(raw) : inputFile(raw);
	if (count <= 0) {
		if (count == -1) std::cout << "Ошибка открытия файла!\n";
		else std::cout << "Пустой ввод или неверное количество слов!\n";
		return 1;
	}
	for (int i = 0; i < count; i++) {
		if (n == 1 && i > 0) text += ' ';
		text += raw[i];
	}
	int last = (int)text.length() - 1;
	while (last >= 0 && text[last] == ' ') last--;
	if (last < 0 || text[last] != '.') {
		std::cout << "Ошибка: в конце текста нужна точка!\n";
		return 1;
	}
	//Отделяем слова от пробелов и знаков препинания
	bool newWord = true;
	for (int i = 0; i <= last; i++) {
		char c = text[i];
		if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
			if (newWord) {
				if (mode == 50) {
					std::cout << "Ошибка: больше 50 слов!\n";
					return 1;
				}
				mode++;
				newWord = false;
			}
			words[mode - 1] += c;
		}
		else newWord = true;
	}
	if (mode == 0) {
		std::cout << "Ошибка: нет слов!\n";
		return 1;
	}
	if (checkforLongWords(words, mode) == -1) return 1;
	std::cout << "Исходный текст: " << text << "\nКол-во слов: " << mode << '\n';
	//2. Редактирование текста
	std::cout << line << "\n2. Редактирование входного текста\n";
	if (n == 1)
		for (int i = 0; i + 1 < count; i++)
			if (raw[i + 1][0] != '.') raw[i] += ' ';
	editInpText(raw, count);
	//3. Выборка слов
	std::cout << '\n' << line << "\n3. Выборка слов\n";
	std::cout << "3.1. В обратном порядке: ";
	outReverse(words, mode);
	std::cout << "\n3.2. В алфавитном порядке: ";
	for (int i = 0; i < mode; i++) words_copy[i] = words[i];
	outAlph(words_copy, mode);
	std::cout << "\n3.3. Без цифр: ";
	outNoNums(words, mode);
	std::cout << "\n3.4. С повторяющимися буквами: ";
	outOnlyTwinLetter(words, mode);
	std::cout << "\n3.5. С повторением первой буквы: ";
	outOnlyFirstTwinLetter(words, mode);
	std::cout << "\n3.6. Буквы, цифры, смешанные слова: ";
	outLettersNumsBoth(words, mode);
	//4. Преобразование слов
	std::cout << '\n' << line << "\n4. Преобразование слов\n";
	std::cout << "4.1. Первая буква прописная: ";
	outFirstUpper(words, mode);
	std::cout << "4.2. Кол-во символов в каждом слове:\n";
	outWordLength(words, mode);
	std::cout << "4.3. Удаление заданных символов\n";
	outDeleteSymbols(words, mode);
	std::cout << "4.4. Замена цифр на буквы: ";
	outNumsToLetters(words, mode);
	std::cout << "4.5. Перенос цифр в конец слова: ";
	outNumsToEnd(words, mode);
	std::cout << "4.6. Вертикальный вывод:\n";
	outVertical(words, mode);
	std::cout << "4.7. Вывод в колонки:\n";
	outColumns(words, mode);
	//5. Поиск подстроки
	std::cout << line << "\n5. Поиск подстроки\n";
	std::cout << "Текст: " << text << "\nВведите подстроку: ";
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	if (!std::getline(std::cin, pat) || pat.empty()) {
		std::cout << "Ошибка: подстрока пуста!\n";
		return 1;
	}
	//Тест 1 — свой текст, тест 2 — разные буквы, тест 3 — нет вхождений,
	//тест 4 — повторы с длинным совпадающим началом.
	std::string texts[4] = { text, "", "", "" };
	std::string pats[4] = { pat, "", "zzzzz", "" };
	unsigned int seed = 42;
	for (int i = 0; i < 1000; i++) {
		seed = 1664525u * seed + 1013904223u;
		texts[1] += char('a' + (seed >> 16) % 26);
	}
	for (int i = 500; i < 505; i++) pats[1] += texts[1][i];
	for (int i = 0; i < 100000; i++) {
		texts[2] += char('a' + i % 5);
		texts[3] += (i % 2 == 0 ? 'a' : 'b');
	}
	texts[3][99999] = 'c';
	for (int i = 99980; i < 100000; i++) pats[3] += texts[3][i];
	const char* names[3] = { "Наивный", "КМП", "Бойер-Мур" };
	for (int t = 0; t < 4; t++) {
		std::vector<int> pos[3];
		double time[3];
		int repeats = (texts[t].length() > 1000) ? 20 : 1000;
		std::cout << "\nТест " << t + 1 << ". Длина текста: " << texts[t].length()
			<< ", образца: " << pats[t].length() << ", прогонов: " << repeats << "\n";
		time[0] = measureTime(naiveSearch, texts[t], pats[t], repeats, pos[0]);
		time[1] = measureTime(KMPSearch, texts[t], pats[t], repeats, pos[1]);
		time[2] = measureTime(boyerMooreSearch, texts[t], pats[t], repeats, pos[2]);
		int best = 0;
		for (int i = 0; i < 3; i++) {
			std::cout << names[i] << " | " << time[i] << " нс | Индексы: ";
			if (pos[i].empty()) std::cout << "нет вхождений";
			else for (int p : pos[i]) std::cout << p << " ";
			std::cout << '\n';
			if (time[i] < time[best]) best = i;
		}
		if (pos[0] == pos[1] && pos[1] == pos[2])
			std::cout << "Позиции совпадают. Быстрее всех: " << names[best] << '\n';
		else std::cout << "Ошибка: позиции не совпадают!\n";
	}
	//6. Удаление дубликатов с сохранением исходного порядка
	std::cout << line << "\n6. Индивидуальное задание. Удаление дубликатов\n";
	int k = 0;
	for (int i = 0; i < mode; i++) {
		int j = 0;
		while (j < k && words[j] != words[i]) j++;
		if (j == k) words[k++] = words[i];
	}
	mode = k;
	for (int i = 0; i < mode; i++) std::cout << words[i] << " ";
	std::cout << "\nОсталось слов: " << mode << '\n';

	//1 и 2
	//std::cout << std::endl;
	//editInpText(words, mode);

	//std::cout << std::endl;
	//outReverse(words, mode);

	//std::cout << std::endl;
	//outAlph(words, mode);

	//std::cout << std::endl;
	//outNoNums(words, mode);

	//std::cout << std::endl;
	//outOnlyTwinLetter(words, mode);

	//std::cout << std::endl;
	//outOnlyFirstTwinLetter(words, mode);

	//std::cout << std::endl;
	//outLettersNumsBoth(words, mode);

	//3
	//std::cout << std::endl;
	//outFirstUpper(words, mode);

	//std::cout << std::endl;
	//outWordLength(words, mode);

	//std::cout << std::endl;
	//outDeleteSymbols(words, mode);

	//std::cout << std::endl;
	//outNumsToLetters(words, mode);

	//std::cout << std::endl;
	//outNumsToEnd(words, mode);

	//std::cout << std::endl;
	//outVertical(words, mode);

	//std::cout << std::endl;
	//outColumns(words, mode);
	
	//std::cout << std::endl;
	//for (int i = 0; i < mode; i++) std::cout << words[i] << " ";
	return 0;
}