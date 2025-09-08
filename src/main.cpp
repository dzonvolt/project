#include <iostream>
#include <string>
#include <vector>
#include <array>
//#include <locale.h>




struct Student {
	std::string fullname;
	std::array<int, 4> marks;

	float GetAvgMark() {
		if (this->marks.empty())return 0.0f;
		int sum = 0;
		for (auto mark : this->marks) {
			sum += mark;
		}

		return (float)sum / this->marks.size();
	}

	bool IsBad() {
		for (auto mark : this->marks) {
			if (mark < 3)return true;
		}
		return false;
	}

	bool IsGood() {
		for (auto mark : this->marks) {
			if (mark != 5)return false;
		}
		return true;
	}

	std::string toString() {
		std::string out = this->fullname + " -";
		for (auto mark : this->marks) {
			out += " " + std::to_string(mark);
		}
		out += " - " + std::to_string(this->GetAvgMark());
		return out;
	}
};



float GetStudentsAvgMark(const std::vector<Student>& students) {
	if (students.empty())return 0.0f;
	float sum = 0;
	for (auto student : students) {
		sum += student.GetAvgMark();
	}
	return sum / students.size();
}


std::vector<Student> GetBadStudents(const std::vector<Student>& students) {
	std::vector<Student> out;
	for (auto student : students) {
		if (student.IsBad())out.push_back(student);
	}
	return out;
}


std::vector<Student> GetGoodStudents(const std::vector<Student>& students) {
	std::vector<Student> out;
	for (auto student : students) {
		if (student.IsGood())out.push_back(student);
	}
	return out;
}




int main() {
	//setlocale(LC_ALL, "");

	std::vector<Student> students;

	int count;
	std::cout << "введите количество студентов для записи" << std::endl;
	if (!(std::cin >> count) || count < 1) {
		std::cout << "неверный ввод" << std::endl;
		return 1;
	}

	students.resize(count);

	for (auto& student : students) {
		std::cout << "введите Ф И О студента" << std::endl;
		std::cin >> student.fullname;
		std::cout << "введите 4 оценки студента" << std::endl;
		for (auto& mark : student.marks) {
			if (!(std::cin >> mark) || mark < 1 || mark > 5 ) {
				std::cout << "неверный ввод" << std::endl;
				return 1;
			}
		}
	}

	std::cout << "студенты: " << std::endl;
	for (auto& student : students) {
		std::cout << student.toString() << std::endl;
	}

	float group_avg = GetStudentsAvgMark(students);
	std::cout << "средний балл по группе: " << group_avg  << std::endl;

	std::cout << "студенты у которых ср балл выше среднего" << std::endl;
	for (auto& student : students) {
		if (student.GetAvgMark() > group_avg)
			std::cout << student.toString() << std::endl;
	}

	auto bad_students = GetBadStudents(students);
	if (bad_students.empty())std::cout << "нет задолжников" << std::endl;
	else {
		std::cout << "студенты задолжники" << std::endl;
		for (auto student : bad_students) {
			std::cout << student.toString() << std::endl;
		}
	}

	auto good_students = GetGoodStudents(students);
	if (good_students.empty())std::cout << "нет отличников" << std::endl;
	else {
		std::cout << "студенты отличники" << std::endl;
		for (auto student : good_students) {
			std::cout << student.toString() << std::endl;
		}
	}

	return 0;
}
