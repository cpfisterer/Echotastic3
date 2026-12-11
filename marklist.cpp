#include "marklist.h"

MarkList::MarkList(){
    size = 0;
    head = nullptr;
    markArray = nullptr;
    keepSorted = false;
    ascend = true;
    sortCol = 10;
}

MarkList::~MarkList(){
    clear();
}

void MarkList::add(Mark* m){
    m->next = head;
    head = m;
    size++;
    if(markArray){
        delete [] markArray;
        markArray = nullptr;
    }
    if(keepSorted){
        this->sort(sortCol,ascend);
    }
}

void MarkList::clear(){
    Mark* m = head;
    Mark* next;

    size = 0;
    while(m){
        next = m->next;
        delete m;
        m = next;
    }
    if(markArray){
        delete [] markArray;
        markArray = nullptr;
    }
    head = nullptr;
}

int MarkList::count(){
    return size;
}

int MarkList::downstream(){
    int down = 0;
    for(int i=0;i<this->count();i++){
        if(this->get(i)->direction<0){
            down++;
        }
    }
    return down;
}

int MarkList::upstream(){
    int up = 0;
    for(int i=0;i<this->count();i++){
        if(this->get(i)->direction>=0){
            up++;
        }
    }
    return up;
}

void MarkList::finalize(){
    Mark * current = head;

    if(markArray) delete [] markArray;
    markArray = new Mark*[static_cast<std::size_t>(size)];
    for(int i = size-1;i >= 0 ;i--){
        markArray[i] = current;
        current = current->next;
    }
}

Mark* MarkList::get(int index){
    if(!markArray)finalize();
    if(index>=0 && index<size) return markArray[index];
    else return nullptr;
}

void MarkList::printOrder(int col){
    for(int i = 0; i < count(); i++){
        qDebug() << i << col << sortValue(i,col);
    }
}

bool MarkList::remove(int index){
    if(get(index) == nullptr || index>(size-1)){
        return false;
    }
    else{
        Mark* m = get(index);
        if(index==size-1){
            head=m->next;
        }
        else{
            get(index+1)->next = get(index-1);
        }
        delete m;
        size--;
        if(markArray){
            delete [] markArray;
            markArray = nullptr;
        }
        if(keepSorted){
            this->sort(sortCol,ascend);
        }
        return true;
    }
}

void MarkList::sort(int col,bool ascending){
    int pass,index;

    keepSorted = true;
    sortCol=col;
    ascend = ascending;
    for(pass = 0;pass < (count()-1);pass++){
        for(index = count()-2;index >= 0; index--){
            if(ascending){
                if(col<10){
                    if(sortValue(index,col) > sortValue(index+1,col)){
                        swap(index,index+1);                        
                    }
                }
                else{
                    if(strcmp(get(index)->op,get(index+1)->op) > 0){
                        swap(index,index+1);
                    }
                }
            }
            else{
                if(col<10){
                    if(sortValue(index,col) < sortValue(index+1,col)){
                        swap(index,index+1);
                    }
                }
                else{
                    if(strcmp(get(index)->op,get(index+1)->op) < 0){
                        swap(index,index+1);
                    }
                }
            }
        }
    }    
}

float MarkList::sortValue(int i, int col){
    switch(col){
        case 0: return float(get(i)->sample);
        case 1: return float(get(i)->pingNumber);
        case 2: return float(get(i)->time);
        case 3: return float(get(i)->range);
        case 4: return float(get(i)->amplitude);
        case 5: return float(get(i)->xangle);
        case 6: return float(get(i)->yangle);
        case 7: return float(get(i)->direction);
        case 8: return float(get(i)->length);
        case 9: return float(get(i)->area);
        default: return 0;
    }
}

void MarkList::swap(int i, int j){
    Mark *m1,*m2,*m3;

    if(j<i){
        int k = i;
        i = j;
        j = k;
    }
    m1 = get(i);
    m2 = get(j);
    m3 = m1->next;
    if((j-i)>1){
        m1->next = m2->next;
        get(i+1)->next = m2;
    }
    else{
        m1->next = m2;
    }
    m2->next = m3;    
    if(j<(size-1)){
        get(j+1)->next = m1;
    }
    else{
        head=m1;
    }
    finalize();
}
