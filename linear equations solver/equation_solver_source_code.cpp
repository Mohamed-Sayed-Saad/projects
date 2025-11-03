

/*

    this program was written as an educational project 
    for the CSE141 - Intro. to Computer Programming Course 
    on summer 2025 semester.

    -----------------------------------------------------
    -<( Faculty of Engineering - Ain Shams University )>-
    -----------------------------------------------------

    supervised by Prof. Mahmoud Khalil


    notes: 
    -------------------------------------------------------------------------------------------------
    1 - theoreticaly this program can solve a system of linear equations up to 100 linear equation
        however, due to the bad time complexity it can only solve < 15 equations in reasonable time
        this problem will be solved in the next version.

    2 - this code is not perfect and may contain some bugs or unhandled edge cases

*/



// written by:
// --------------------------
// 1 - Mohamed Sayed Saad
// 2 - karim tarek  
// 3 - youssef mohamed anwar   
// 4 - Mazen Ashraf sobhi  











#include <iostream>
#include <cstdlib>
#include <cstring>
#include <string>

using namespace std;

// 2D array of coefficients and the term free of x
float coefficients[100][100] = {}; 
float free_of_x_terms[100] = {};
int number_of_variables[100] = {};

void parse(const char equation[], int equation_number)
{
    int i = 0;  // index
    int s = 0;  // start
    int ic = 0; // index of coefficient or x_number
    int x_index = 0; // index of x

    bool is_x_term = false; // flag that indecates if the term got x or not
    float free_of_x = 0; 
    char x_number[3];
    char coefficient[10];
    for (int k = 0; k < 10; k++) coefficient[k] = '\0';
    for (int k = 0; k < 3; k++) x_number[k] = '\0'; 

    int max_x_number = 0;

    
    
    while(true)
    {
        // moving till the end of the term
        if (equation[i] == '+' || ( i != 0  && equation[i] == '-' ) || equation[i] == '=')
        {

            //moving on characters in term
            for (int m = s; m < i; m++) {
                // checking if the term contain x
                if (equation[m] == 'x')
                {
                    is_x_term = true;
                    x_index = m;
                }
            }


            if (is_x_term)
            {

                // moving on the characters after x till the end of the term
                for (int l = x_index + 1; l < i; l++) {
                    x_number[ic] = equation[l];
                    ic++;
                }
                ic = 0;

                // calculating the max x number
                if (atoi(x_number) > max_x_number) max_x_number = atoi(x_number);

                // storing the coefficient of x
                for (int k = s; k < x_index; k++)
                {
                    coefficient[ic] = equation[k];
                    ic++;
                }
                ic = 0;

                // handling ( -x or +x ) situations 
                if (equation[x_index - 1] == '-')
                {
                    coefficient[0] = '-';
                    coefficient[1] = '1';

                }
                else if (equation[x_index - 1] == '+') {
                    coefficient[0] = '+';
                    coefficient[1] = '1';
                }
                else if (x_index == 0) {
                    coefficient[0] = '1';
                }


                //parsing the coefficient in the right place in the 2D array
                coefficients[equation_number - 1][atoi(x_number) - 1] += atof(coefficient);

                for (int k = 0; k < 10; k++) coefficient[k] = '\0'; //clearing coefficient for the next term
                for (int k = 0; k < 3; k++) x_number[k] = '\0'; //clearing x_number for the next term

                //number_of_variables[(x_number)-1];
                
            }


            // handling the terms free of x (before '=' sign)
            if ( !is_x_term )
            {

                for (int m = s; m < i; m++)
                {                                          
                                                            
                    coefficient[ic] = equation[m];
                    ic++;          
                }
                ic = 0;

                free_of_x += ( (-1.0) * atof(coefficient) );
                for (int k = 0; k < 10; k++) coefficient[k] = '\0';


            }
            
            is_x_term = false;
            s = i;
                
        }

        if (equation[i] == '=') break;
        
    }

    // adding the term after = sign to free_of_x
    for (int m = i+1; equation[m] != '\0'; m++)
    {                                                           
        coefficient[ic] = equation[m];
        ic++;                          
    }
    free_of_x += atof(coefficient);
    //parsing the the term free of x in right place in the 1D array
    free_of_x_terms[equation_number - 1] = free_of_x;


    number_of_variables[equation_number - 1] = max_x_number;
}

void print_equation(int equation_number) 
{
    for (int i = 0; i <= number_of_variables[equation_number-1];i++) {//0 1 2 3 4 5, 
        
        if (i != number_of_variables[equation_number - 1]) {
            
            if (coefficients[equation_number - 1][i] > 0 && i != 0) cout << '+';

            cout << coefficients[equation_number - 1][i] << 'x' << i + 1;
        }
        else {
            cout << '=' << free_of_x_terms[equation_number - 1] << '\n';
        }
    }
}

void print_number_of_variables(int number_of_equations) {

    int max_num_of_variable = 0;

    for (int i = 0; i < number_of_equations; i++) {
        if (number_of_variables[i] > max_num_of_variable) 
            max_num_of_variable = number_of_variables[i];
    }

    cout << max_num_of_variable;
}

void add_two_eq(int equation1, int equation2) {

    float added_equation[101] = {}; //{1, 2, 3 , 10}
    int bigger_num_of_vars = (number_of_variables[equation1-1] > number_of_variables[equation2-1]? number_of_variables[equation1 - 1] : number_of_variables[equation2 - 1]);

    for (int i = 0; i < bigger_num_of_vars; i++)
    {
        // adding the x terms
        added_equation[i] = coefficients[equation1-1][i] + coefficients[equation2-1][i];
    }

    //adding the terms free of X
    added_equation[bigger_num_of_vars] = free_of_x_terms[equation1-1] + free_of_x_terms[equation2-1];


    for (int i = 0; i <= bigger_num_of_vars; i++) {

        if (i != bigger_num_of_vars) {

            if (added_equation[i] > 0 && i != 0) cout << '+';
            cout << added_equation[i] << 'x' << i + 1;

        }
        else {
            cout << '=' << added_equation[bigger_num_of_vars] << '\n';
        }
    }

}

void subtract_two_eq(int equation1, int equation2) {
    float added_equation[101];
    int bigger_num_of_vars = (number_of_variables[equation1 - 1] > number_of_variables[equation2 - 1] ? number_of_variables[equation1 - 1] : number_of_variables[equation2 - 1]);

    for (int i = 0; i < bigger_num_of_vars; i++)
    {
        // adding the x terms
        added_equation[i] = coefficients[equation1 - 1][i] - coefficients[equation2 - 1][i];
    }

    //subtract the terms free of X
    added_equation[bigger_num_of_vars] = free_of_x_terms[equation1 - 1] - free_of_x_terms[equation2 - 1];


    for (int i = 0; i <= bigger_num_of_vars; i++) {

        if (i != bigger_num_of_vars) {

            if (added_equation[i] > 0 && i != 0) cout << '+';
            cout << added_equation[i] << 'x' << i + 1;

        }
        else {
            cout << '=' << added_equation[bigger_num_of_vars] << '\n';
        }
    }
}

bool start_with(string text, string word)
{ 
  
    for (int i = 0; i < word.size(); i++) {
        if (text[i] == word[i]) continue;
        return false;
    }
    return true;
}

void print_coeff_matrix(int num_of_eqs) {

    cout << endl;

    for (int i = 0; i < num_of_eqs; i++) {

        for (int j = 0; j < num_of_eqs; j++) {

            cout << coefficients[i][j] << ' ';

        }
        cout << endl;
    }
    cout << endl;
}

void matrix_xn(float D_x[][100], int x_num, int num_of_eqs) {

    
    int c = 0;
    for (int i = 0; i < num_of_eqs; i++) {
        for (int j = 0; j < num_of_eqs; j++) {

            if (j != x_num - 1) D_x[i][j] = coefficients[i][j];
            else
            {
                D_x[i][j] = free_of_x_terms[c];
                c++;
            }

        }
    }

}

int x_num_of(string s) {// handling if the x number more than 1 digit

    char x_num[4] = "\0\0\0";
    int c = 0;
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == 'x') { 

            for (int j = i + 1; j < s.size(); j++) {
                x_num[c] = s[j];
                c++;
            }
            break;
        }       
    }
    return atoi(x_num);
}

int first_num(string op) {//add 10 30
    char arr[4] = "\0\0\0";
    int k = 0;

    for (int i = 0; i < op.size(); i++) {
        if (op[i] == ' ') {
            
            for (int j = i + 1; op[j] != ' '; j++) {
                arr[k] = op[j];
                k++;
            }
            break;
        }
    }

    return atoi(arr);
}

int second_num(string op) {
    char arr[4] = "\0\0\0";// add 10 30
    int c = 0;

    for (int i = 0; i < op.size() ; i++) {
        if (op[i] == ' ') {
            c++;
        }

        if (c == 2) {
            i++;
            for (int j = 0; i < op.size(); j++) {
                arr[j] = op[i];
                i++;
            }
        }
    }

    return atoi(arr);
}


void getMinor(float mat[100][100], float temp[100][100], int p, int q, int n) {

    int i = 0, j = 0;      

    for (int row = 0; row < n; row++) {         
        for (int col = 0; col < n; col++) {  

            if (row != p && col != q) {    

                temp[i][j] = mat[row][col];  
                j++;
                if (j == n - 1) {              
                    j = 0;                     
                    i++;                       
                }
            }
        }
    }
}

float determinant(float mat[100][100], int n) {

    if (n == 1) return mat[0][0];                          
    if (n == 2) return mat[0][0] * mat[1][1] - mat[0][1] * mat[1][0];


    float det = 0;                                          
    int sign = 1; // + - + -                                         
    float temp[100][100] = {};

    for (int f = 0; f < n; f++) {// 0 1 2 3 4 . . . n-1                          
        getMinor(mat, temp, 0, f, n);                      
        det += sign * mat[0][f] * determinant(temp, n - 1);
        sign = -sign;                                     
    }

    return det;                                           
}

void solve(int n) {

    float dx[100][100] = {};
    float d = determinant(coefficients, n);

    for (int i = 0; i < n; i++) {
        matrix_xn(dx, i + 1, n);

       

        if (d == 0) {
            cout << "system has no solution or infinitely many solutions";
            break;
        }
        cout << 'x' << i + 1 << '=' << ( determinant(dx, n) / d )<< endl;
        dx[100][100] = {};
    }
}


int main()
{
    float D_x[100][100] = {}; 

    int n = 0; // number of equations
    string equations[100] = {}; // array of equations of max 100 equation


    // taking number of equations from user
    cin >> n;



    // taking n equations from user and adding them to the equations array
    for (int i = 0; i < n; i++)
    {
        string eq;

        cin >> eq;

        equations[i] = eq;

    }

    //parsing equation into arrays
    for (int i = 0; i < n; i++)
    {
        parse((equations[i].c_str()), i + 1);
    }

    string operation;


    while (true) {
        getline(cin, operation);

        if (operation == "quit") break;

        else if (operation == "num_vars") print_number_of_variables(n);

        else if (start_with(operation, "equation")) print_equation((int)(operation[operation.size() - 1] - '0'));

        else if (start_with(operation, "add")) add_two_eq(first_num(operation), second_num(operation));

        else if (start_with(operation, "subtract")) subtract_two_eq(first_num(operation), second_num(operation));

        else if (operation == "D" || operation == "d") print_coeff_matrix(n);

        else if (start_with(operation, "D x") || start_with(operation, "d x"))
        {
            matrix_xn(D_x, x_num_of(operation), n);

            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {

                    cout << D_x[i][j] << ' ';
                    D_x[i][j] = 0;
                }
                cout << endl;
            }
        }

        else if (operation == "D_value" || operation == "d_value") cout << determinant(coefficients, n) << endl;
        else if (operation == "solve") solve(n);




    }




} 