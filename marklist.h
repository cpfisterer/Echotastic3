#ifndef MARKLIST_H
#define MARKLIST_H

/*
 *  MarkList.h
 *
 *  Created by Carl Pfisterer on 8/21/09.
 *  Copyright 2009 Alaska Deptartment of Fish and Game. All rights reserved.
 *
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <QDebug>


//----------------------------------------------------------
//	Structure to hold mark information
//----------------------------------------------------------
struct Mark {
    int sample;
    int pingNumber;
    float range;
    float time;
    float amplitude;
    float xangle;
    float yangle;
    float direction;
    float length;
    float area;
    char op[4];
    Mark* next;
    Mark(){
        next = nullptr;
        pingNumber = 0;
        sample = 0;
        range = 0.0;
        time = 0.0;
        amplitude = 0.0;
        xangle = 0.0;
        yangle = 0.0;
        direction = 0.0;
        length = 0.0;
        area = 0.0;
        strcpy(op, "XXX");
    }
};

//------------------------------------------------------------
//	Linked list of marks
//------------------------------------------------------------
class MarkList
{
private:
    void finalize();
    Mark* head;
    Mark** markArray;
    void printOrder(int col);
    int size;
    void swap(int i,int j);
    float sortValue(int i,int col);
    bool keepSorted,ascend;
    int sortCol;

protected:

public:
    MarkList();
    ~MarkList();
    void add(Mark* m);
    void clear();
    int count();
    int downstream();
    Mark* get(int index);
    bool remove(int index);
    void sort(int col,bool ascending);
    int upstream();
};

#endif // MARKLIST_H
