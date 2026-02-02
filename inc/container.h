#ifndef _CONTAINER_H
#define _CONTAINER_H

#define EMPTY 0
#define FIXED 1
#define NOTFIXED 2
#define NEWPLACED 3

#define START 0
#define END 1

#include <string>
#include <map>
#include <vector>
#include <iostream>


class Point{
public:
    double x = 0, y = 0;
};

class Gap;
class Interval;


class InsertionPoint{
public:
    std::vector<Interval> insertion_point;

    void print();
};


class Queue{
public:
    int first_d, second_d;
    std::vector<Interval> candidate_intervals;
};

class EndPoint{
public:
    Interval *original_interval = nullptr;
    double pos = 0;
    bool status = START;
    bool poped = false;

    void print();
};

class Cell{
public:
    double x = 0, y = 0;//origin x, y
    double w = 0, h = 0;
    bool fixed = false;
    bool placed = false;
    std::string name;

    Cell();
    Cell(double ix, double iy, double iw, double ih, std::string iname);
    Point getUpRight();
    Gap getGap();
    void print();
};

class Gap{
public:
    double start_x = 0, end_x = 0;
    int status = EMPTY;
    Cell *cell_ptr= nullptr;

    Gap();
    Gap(double istart_x, double iend_x, int istatus, Cell* icell_ptr);
    double getLength();
    void print();
};

class Segment{
public:
    int r = 0;//for recording which row is it on
    double start_x = 0, end_x = 0;
    std::vector<Gap> gap_vec;
    std::vector<Cell*> cell_reference;

    void updateSegment(Gap g);
    void insertCell(Cell *target_cell);
    bool positionLegal(Cell *target_cell);
    void print();
    void clear();
    void clearCell();
};


class Row{
public:
    double start_x = 0, start_y = 0;
    double site_w = 0, site_h = 0;
    int site_nums = 0;
    std::vector<Gap> gap_vec;

    Row(){};
    Row(double start_x, double start_y, double site_w, double site_h, int site_nums);

    Cell* findLowerBound(double origin_x);
    bool positionLegal(Cell* target_cell);
    void insertCell(Cell* target_cell);
    void removeCell(Cell* target_cell);

    void printGap();
    void print();
};

class Window{
public:
    double start_x = 0, start_y = 0, end_x = 0, end_y = 0;
    double w = 0, h = 0;
    std::vector<Segment> local_segments;//for storing local segments
    std::vector<int> rows_in_die;//the original rows in die
    std::vector<Cell*> local_cell_list;

    void print();
    void clear();
    void findLocalCell(std::vector<std::string> &non_local_cell);
    std::vector<Interval> listIntervals();
    void sortLocalCell();
    std::vector<Cell> findLeftMost();
    std::vector<Cell> findRightMost();
};

class Interval{
public:
    int row = 0;
    std::string left_cell, right_cell;
    double left_most_pos = 0, right_most_pos = 0;

    Interval();
    Interval(int irow, std::string ileft_cell, std::string iright_cell, double ileft_most_pos, double iRight_most_pos);
    void print();
    bool operator==(const Interval &other_i) const;
};

bool intersect(Gap seg_a, Gap seg_b);


#endif