#include<iostream>
#include<vector>
#include<string>
using namespace std;

struct item{

    int part_number;
    string description;
    int quantity;
};
int find(vector<item>& inv, int part_num){
    int left=0;
    int right=inv.size()-1;
    int mid=right/2;
    while(left<=right){
        if(part_num==inv[mid].part_number)return mid;
        if(part_num<inv[mid].part_number){
            right=mid-1;
        }else{
            left=mid+1;
        }
        mid=left+(right-left)/2;
    }
    return -1;
}
void add(vector<item>& inv,item& newItem){
    int part_num=newItem.part_number;
    int index=find(inv,part_num);
    if(index!=-1){
        inv[index].quantity+=newItem.quantity;
        return;
    }
    int pos=0;
    while(pos<inv.size()&&inv[pos].part_number<newItem.part_number){
        pos++;
    }
    inv.insert(inv.begin()+pos,newItem);
}
void show(vector<item>& inv,int part_num){
    int index=find(inv,part_num);
    if(index!=-1){
        cout<<"part_number: "<<inv[index].part_number<<endl;
        cout<<"description: "<<inv[index].description<<endl;
        cout<<"quantity: "<<inv[index].quantity<<endl;
        return;
    }
}
void remove(vector<item>& inv,int part_num,int q){
    int index=find(inv,part_num);
    if(index!=-1){
        if(q>=inv[index].quantity){
            cout<<"all of "<<inv[index].description<<" have been removed"<<endl;
            inv.erase(inv.begin()+index);
        }else{
            cout<<q<<" of "<<inv[index].description<<" have been removed"<<endl;
            inv[index].quantity-=q;
        }
        
        return;
    }
    cout<<"item not found"<<endl;
}
void list(vector<item>& inv){
    for(int i=0;i<inv.size();i++){
        cout<<"part_number: "<<inv[i].part_number<<endl;
        cout<<"description: "<<inv[i].description<<endl;
        cout<<"quantity: "<<inv[i].quantity<<endl;
    }
}
int main() {
    vector<item> inv;
    cout<<find(inv,101)<<endl;
    show(inv,101);
    remove(inv,101,5);
    list(inv);

    cout<<"add test: "<<endl;
    item i1={105,"item1",50};
    item i2={101,"item2",100};
    item i3={108,"item3",40};
    item i4={103,"item4",30};
    add(inv,i1);
    add(inv,i2);
    add(inv,i3);
    add(inv,i4);
    list(inv);
    item i4_add={103,"item4",25};
    add(inv,i4_add);
    show(inv,103);

    cout<<"find test"<<endl;
    cout<<find(inv,101)<<endl;
    cout<<find(inv,108)<<endl;
    cout<<find(inv,104)<<endl;
    show(inv, 108);

    cout<<"remove test:"<<endl;
    remove(inv, 105, 15);
    show(inv, 105);
    remove(inv,101,100);
    remove(inv,108,999);
    remove(inv,999,1);

    cout<<"list test:"<<endl;
    list(inv);

    return 0;
}