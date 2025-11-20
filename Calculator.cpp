#include <iostream>
#include <cmath>
#include <string>

using namespace std;

const double Pi = 3.141592653589793;

struct Params {
	Params() = default;

	Params(double exit_a_, double delta_t_, double T_) : exit_a(exit_a_), delta_t(delta_t_), T(T_) {

	}

	double exit_a = 0.0;
	double delta_t = 0.0;
	double T = 0.0;
};

class Calculator {
public:

	Calculator() = default;

	Calculator( double enter_a) : enter_A_(enter_a) {

	}

	pair<double, double> Calc(Params params) {
		double W = 20.0 * log10(params.exit_a / enter_A_);
		double phase = -360.0 * params.delta_t / params.T;

		return { W, phase };

	}

	static double CalcPhaseDB(double waves) {
		double res = 0;

		res = log10(waves * 2 * Pi);

		return res;
	}


private:
	double enter_A_;

};



double ReadValue(istream& is) {
	string token;
	if (!(is >> token)) {
		return 0.0;
	}

	for (char& c : token) {
		if (c == ',') {
			c = '.';
		}
	}

	size_t pos = token.find('*');

	if (pos == string::npos) {
		return stod(token);
	}
	else {
		string left = token.substr(0, pos);
		string right = token.substr(pos + 1);

		double a = stod(left);
		double b = stod(right);
		return a * b;
	}

}

istream& operator>>(istream& is, Params& params) {
	params.exit_a = ReadValue(is);
	params.delta_t = ReadValue(is);
	params.T = ReadValue(is);

	return is;
}

template <typename Container>
ostream& operator<<(ostream& out, Container& params) {
	out << "Модуль част-передаточной функции : "s << params.first << " ЛФЧХ : "s << params.second << endl;

	return out;
}

int main() {
	Calculator calculator(2);

	while (true) {
		cout << "Выберите режим:\n"s
			<< " 1 - посчитать Модуль част-передаточной функции и ЛФЧХ по трем значениям\n"s
			<< " 2 - посчитать фазу в ДБ по частоте\n"s
			<< " 0 - выход\n"s
			<< "Ваш выбор: "s;

		int mode;
		if (!(cin >> mode)) {         
			break;
		}

		if (mode == 0) {
			break;                    
		}
		else if (mode == 1) {
			Params params;
			cout << "Введите выходную амплитуду(можно произведением), дельта Т, T: "s;
			while (cin >> params) {
				auto result = calculator.Calc(params);
				cout << result << '\n';
			}
		}
		else if (mode == 2) {
			double waves = 0.0;
			cout << "Введите частоту : "s;
			while (cin >> waves) {
				double result_waves = Calculator::CalcPhaseDB(waves);
				cout << "Фаза : "s << result_waves << '\n';
			}
		}
		else {
			cout << "Надо что то другое попробовать ))\n"s;
		}
	}

	return 0;
}
