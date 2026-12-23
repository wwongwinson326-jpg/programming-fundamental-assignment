#include <iostream>
using namespace std;

const double PI = 3.14;
const double RADIUS = 5.4;

int main()
{
    float area;
	float circumference;
    circumference = 2 * PI * RADIUS;
    area = PI*RADIUS*RADIUS;
    cout<<"the circumference is "<<circumference<<endl;
    cout<<"the area is "<<area<<endl;

    return 0;
}
