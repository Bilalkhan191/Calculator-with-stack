#include <iostream>
#include <stack>
#include <sstream>
#include <vector>
#include <algorithm>
#include <map>
#include <cmath>

using namespace std;

// -----------------------------------------
// EXPLANATION
// -----------------------------------------
void explainExpressions() {

    cout << "\n========== INFIX AND POSTFIX ==========\n";

    cout << "\nINFIX:\n";
    cout << "Operator is written between numbers.\n";
    cout << "Example: 5 + 3\n";

    cout << "\nPOSTFIX:\n";
    cout << "Operator is written after numbers.\n";
    cout << "Example: 5 3 +\n";

    cout << "\nPostfix is easier for stack evaluation.\n";
}

// -----------------------------------------
// PRECEDENCE
// -----------------------------------------
int precedence(char op) {

    if (op == '+' || op == '-')
        return 1;

    if (op == '*' || op == '/')
        return 2;

    return 0;
}

// -----------------------------------------
// INFIX TO POSTFIX
// -----------------------------------------
string infixToPostfix(string expression) {

    stack<char> s;

    string postfix = "";

    for (int i = 0; i < expression.length(); i++) {

        char ch = expression[i];

        if (ch == ' ')
            continue;

        // MULTI DIGIT NUMBER
        if (isdigit(ch)) {

            while (isdigit(expression[i])) {

                postfix += expression[i];
                i++;
            }

            postfix += ' ';
            i--;
        }

        else if (ch == '(') {

            s.push(ch);
        }

        else if (ch == ')') {

            while (!s.empty() && s.top() != '(') {

                postfix += s.top();
                postfix += ' ';
                s.pop();
            }

            s.pop();
        }

        else {

            while (!s.empty() &&
                   precedence(s.top()) >= precedence(ch)) {

                postfix += s.top();
                postfix += ' ';
                s.pop();
            }

            s.push(ch);
        }
    }

    while (!s.empty()) {

        postfix += s.top();
        postfix += ' ';
        s.pop();
    }

    return postfix;
}

// -----------------------------------------
// EVALUATE POSTFIX
// -----------------------------------------
double evaluatePostfix(string postfix) {

    stack<double> s;

    stringstream ss(postfix);

    string token;

    while (ss >> token) {

        if (isdigit(token[0])) {

            s.push(stod(token));
        }

        else {

            double b = s.top();
            s.pop();

            double a = s.top();
            s.pop();

            switch (token[0]) {

                case '+':
                    s.push(a + b);
                    break;

                case '-':
                    s.push(a - b);
                    break;

                case '*':
                    s.push(a * b);
                    break;

                case '/':
                    s.push(a / b);
                    break;
            }
        }
    }

    return s.top();
}

// -----------------------------------------
// SHOW RESULT
// -----------------------------------------
void showCalculation(string infix) {

    string postfix =
        infixToPostfix(infix);

    double result =
        evaluatePostfix(postfix);

    cout << "\nInfix Expression  : "
         << infix << endl;

    cout << "Postfix Expression: "
         << postfix << endl;

    cout << "Final Result      : "
         << result << endl;
}

// -----------------------------------------
// TAKE MULTIPLE NUMBERS
// -----------------------------------------
vector<double> inputNumbers() {

    int n;

    cout << "\nHow many numbers? ";
    cin >> n;

    vector<double> numbers(n);

    cout << "Enter numbers:\n";

    for (int i = 0; i < n; i++) {

        cin >> numbers[i];
    }

    return numbers;
}

// -----------------------------------------
// CREATE INFIX
// -----------------------------------------
string createInfix(vector<double> numbers,
                   char op) {

    string infix = "";

    for (int i = 0; i < numbers.size(); i++) {

        infix += to_string((int)numbers[i]);

        if (i != numbers.size() - 1) {

            infix += " ";
            infix += op;
            infix += " ";
        }
    }

    return infix;
}

// -----------------------------------------
// MEAN
// -----------------------------------------
void calculateMean() {

    vector<double> data =
        inputNumbers();

    double sum = 0;

    for (double x : data)
        sum += x;

    string infix =
        createInfix(data, '+');

    string postfix =
        infixToPostfix(infix);

    cout << "\nInfix Expression  : "
         << infix << endl;

    cout << "Postfix Expression: "
         << postfix << endl;

    cout << "Mean Result       : "
         << sum / data.size()
         << endl;
}

// -----------------------------------------
// MEDIAN
// -----------------------------------------
void calculateMedian() {

    vector<double> data =
        inputNumbers();

    sort(data.begin(), data.end());

    cout << "\nSorted Numbers: ";

    for (double x : data)
        cout << x << " ";

    double median;

    int n = data.size();

    if (n % 2 == 0) {

        median =
        (data[n / 2 - 1]
        + data[n / 2]) / 2;
    }

    else {

        median = data[n / 2];
    }

    cout << "\nMedian Result     : "
         << median << endl;
}

// -----------------------------------------
// MODE
// -----------------------------------------
void calculateMode() {

    int n;

    cout << "\nHow many numbers? ";
    cin >> n;

    vector<int> data(n);

    map<int, int> freq;

    cout << "Enter numbers:\n";

    for (int i = 0; i < n; i++) {

        cin >> data[i];

        freq[data[i]]++;
    }

    int mode = data[0];
    int maxCount = 0;

    for (auto x : freq) {

        if (x.second > maxCount) {

            maxCount = x.second;
            mode = x.first;
        }
    }

    cout << "\nMode Result       : "
         << mode << endl;
}

// -----------------------------------------
// SQUARE
// -----------------------------------------
void calculateSquare() {

    double num;

    cout << "\nEnter number: ";
    cin >> num;

    cout << "\nInfix Expression  : "
         << num << " * " << num
         << endl;

    cout << "Postfix Expression: "
         << num << " "
         << num << " *"
         << endl;

    cout << "Square Result     : "
         << num * num
         << endl;
}

// -----------------------------------------
// MAIN PROGRAM
// -----------------------------------------
int main() {

    explainExpressions();

    int choice;

    do {

        cout << "\n\n========== MENU ==========\n";

        cout << "1. Addition\n";
        cout << "2. Subtraction\n";
        cout << "3. Multiplication\n";
        cout << "4. Division\n";
        cout << "5. Mean\n";
        cout << "6. Median\n";
        cout << "7. Mode\n";
        cout << "8. Square\n";
        cout << "9. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        // ADDITION
        if (choice == 1) {

            vector<double> numbers =
                inputNumbers();

            string infix =
                createInfix(numbers, '+');

            showCalculation(infix);
        }

        // SUBTRACTION
        else if (choice == 2) {

            vector<double> numbers =
                inputNumbers();

            string infix =
                createInfix(numbers, '-');

            showCalculation(infix);
        }

        // MULTIPLICATION
        else if (choice == 3) {

            vector<double> numbers =
                inputNumbers();

            string infix =
                createInfix(numbers, '*');

            showCalculation(infix);
        }

        // DIVISION
        else if (choice == 4) {

            vector<double> numbers =
                inputNumbers();

            string infix =
                createInfix(numbers, '/');

            showCalculation(infix);
        }

        // MEAN
        else if (choice == 5) {

            calculateMean();
        }

        // MEDIAN
        else if (choice == 6) {

            calculateMedian();
        }

        // MODE
        else if (choice == 7) {

            calculateMode();
        }

        // SQUARE
        else if (choice == 8) {

            calculateSquare();
        }

        else if (choice == 9) {

            cout << "\nProgram Ended.\n";
        }

        else {

            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 9);

    return 0;
}
