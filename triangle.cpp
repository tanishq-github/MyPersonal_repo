#include <iostream>
#include <cstring>
#include <vector>

using namespace std;

struct Triangle {
   double a, b, c;
    int area;
};
int main(){
    
    int p;
    int n;
    cout << "Enter the number of triangles: ";
    cin >> n;
    cout << endl;
    vector<Triangle> triangles(n);
    cout << "Enter the lengths of the three sides of a triangle: ";
    for (int i = 0; i < n; i++) {
        cin >> triangles[i].a >> triangles[i].b >> triangles[i].c;
    }
    
    cout << endl;

}
