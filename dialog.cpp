#include "dialog.h"
#include "ui_dialog.h"

#include <algorithm>
#include <random>

Dialog::Dialog(shit *tmp) :
    QWidget(tmp->parent),
    ui(new Ui::Dialog)
{
    ui->setupUi(this);

    // Set default value for spinBox
    ui->spinBox->setValue(50);

    setWindowFlags(Qt::Drawer);
    setWindowModality(Qt::ApplicationModal);
    setWindowTitle("Choose");

    Parent = tmp->parent;
    flag = tmp->flag;
}


Dialog::~Dialog()
{
    delete ui;
}

void Qsortiig(QVector<int>& arr, int low, int high, QVector<QPair<int,int> >& res)
{
    if (high <= low) return;
    int i = low;
    int j = high;
    int key = arr[low];
    while (true)
    {
        while (arr[i] <= key)
        {
            i++;
            if (i == high){
                break;
            }
        }
        while (arr[j] >= key)
        {
            j--;
            if (j == low){
                break;
            }
        }
        if (i >= j) break;
        std::swap(arr[i],arr[j]);
        res.push_back({i,j});
    }
    arr[low] = arr[j];
    arr[j] = key;
    res.push_back({j,low});
    Qsortiig(arr, low, j - 1, res);
    Qsortiig(arr, j + 1, high, res);
}
void insertSort(QVector<int>& arr, int n, int start, int incr,QVector<QPair<int,int> >& res){
    int i, j;
    for(i=start+incr; i<n; i = i+incr){
        int it = arr[i];
        for(j=i; j>=incr; j=j-incr){
            if(it < arr[j-incr]){
                arr[j] = arr[j-incr];
                res.push_back({j, j-incr});
            }
            else
                break;
        if(i!=j)
            arr[j] = it;
        }
    }
}
void hillsort(QVector<int>& arr,QVector<QPair<int,int> >& res,int n){
    int gap, j;
    for(gap=n/2; gap>=2; gap=gap/2){
        for(j=0; j<gap; j++)
            insertSort(arr, n, j, gap,res);
    }
    insertSort(arr, n, 0, 1, res);
}
void insertsort2(int val,QVector<int>& tmp,QVector<QPair<int,int> >& swaping){
    int i, j;
    int start,gap;
    start = 0;
    for(int w=val/2; w>1; w=w/2){
        gap = w;
    for(int z=0; z<gap; z++){
    for(i=start+gap+z; i<val; i=i+gap){
        int temp = tmp[i];
        for(j=i; j-gap>=0; j=j-gap){
            if(temp < tmp[j-gap]){
                tmp[j] = tmp[j-gap];
                swaping.push_back({j, j-gap});
            }
            else
                break;
        }
        if(i!=j){
            tmp[j] = temp;
        }
    }
    }
    }
    for(i=0; i<val; i++){
        int temp = tmp[i];
        for(j=i; j>0; j--){
            if(temp < tmp[j-1]){
                tmp[j] = tmp[j-1];
                swaping.push_back({j, j-1});
            }
            else
                break;
        }
        if(i!=j){
            tmp[j] = temp;
        }
    }
}
void Dialog::generate()
{
    int val=ui->spinBox->value();
    QVector<int> elements;
    QVector<QPair<int,int> > swaping;
    for(int i=1;i<=val;++i) elements.push_back(i);
    std::shuffle(elements.begin(),elements.end(),std::default_random_engine(std::random_device()()));
    auto tmp = elements;
    if(flag==1)
    {
        int i, j;
        for(i=0; i<val; i++){
            int temp = tmp[i];
            for(j=i; j>0; j--){
                if(temp < tmp[j-1]){
                    tmp[j] = tmp[j-1];
                    swaping.push_back({j, j-1});
                }
                else
                    break;
                }
            if(i!=j){
                    tmp[j] = temp;
            }
        }
    }
    else if(flag==2)
    {

        insertsort2(val,tmp,swaping);
    }
    node Node{Parent,val,&elements,&swaping};
    (new Sorting(&Node))->show();
    close();
}
