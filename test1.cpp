# include <iostream>
# include <vector>
# include <string>
using namespace std;
int main(){
    vector<string> name = {"Minahil","Mahib"};
    cout<<"first name is "<<name[0]<<endl;
    cout<<"second name is "<<name[1]<<endl;
    name.push_back("Ahmad");
    cout<<"third name is "<<name[2]<<endl;
    cout<<"total names are "<<name.size()<<endl;
    return 0;


}






