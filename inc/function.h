#ifndef _FUNCTION_H
#define _FUNCTION_H

//the size of a window(cell + xtimes cell width/height)
#define WINDOW_W_SIZE 3
#define WINDOW_H_SIZE 4

#include <iostream>
#include <fstream>
#include <vector>
#include <stdio.h>
#include <sstream>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <iomanip>
#include <cmath>
#include <climits>
#include <time.h>

#include "container.h"

void findRowsOn(Cell *cell_ptr, std::vector<Row> &row_vec, std::vector<int> &y_rows);
bool inBound(Cell *cell_ptr, Window &copied_window);

void readInput(std::ifstream &input, std::vector<Row> &row_vec, std::unordered_map<std::string, Cell> &FF_map, std::unordered_map<std::string, Cell> &C_map);
void readOPT(std::vector<std::string> &cell_to_remove, Cell &target_cell, std::ifstream &input);
void initialPlacement(std::vector<Row> &row_vec, std::unordered_map<std::string, Cell> &FF_map, std::unordered_map<std::string, Cell> &C_map);
void legalization(std::ifstream &input, std::ofstream &output, std::vector<Row> &row_vec, std::unordered_map<std::string, Cell> &FF_map);
void tetrisLegalization(std::ifstream &input, std::ofstream &output, std::vector<Row> &row_vec, std::unordered_map<std::string, Cell> &FF_map);
void removeCell(std::vector<std::string> &cell_to_remove, std::vector<Row> &row_vec, std::unordered_map<std::string, Cell> &FF_map);
void randomRelocateCell(Cell &target_cell, std::vector<Row> &row_vec, int &rand_times);

void simplePlace(Cell *cell_ptr, std::vector<Row> &row_vec, std::vector<Cell*> &cell_unplaced); 
void brutePlace(std::ofstream &output, std::vector<Row> &row_vec, std::unordered_map<std::string, Cell> &FF_map, std::vector<Cell*> &cell_unplaced);
void randomPlace(std::ofstream &output, std::vector<Row> &row_vec, std::vector<Cell*> &cell_unplaced, std::unordered_map<std::string, Cell> &FF_map);
void realRandomPlace(std::ofstream &output, std::vector<Row> &row_vec, std::vector<Cell*> &cell_unplaced, std::unordered_map<std::string, Cell> &FF_map);
void tetrisPlace(std::ofstream &output, std::vector<Row> &row_vec, std::vector<Cell*> &cell_unplaced, std::unordered_map<std::string, Cell> &FF_map_temp);

void outputDrawLg(std::ofstream &draw_output, double die_lowLx, double die_lowLy, double die_upRx, double die_upRy, std::unordered_map<std::string, Cell> &FF_map, std::unordered_map<std::string, Cell> &C_map);
void outputResult(std::ofstream &draw_output, int alpha, int beta, double die_lowLx, double die_lowLy, double die_upRx, double die_upRy, std::unordered_map<std::string, Cell> &FF_map, std::unordered_map<std::string, Cell> &C_map, std::vector<Row> &row_vec);

void copyWindow(Cell *target_cell, Window &copied_window, std::vector<Row> &row_vec, std::unordered_map<std::string, Cell> &FF_map);
Segment findLocalSegment(Row row, double start_x, double start_y, double w, double h);
bool cellInWindow(Cell *target_cell, double window_start_x, double window_start_y, double window_w, double window_h);

std::vector<Interval> listIntervals(Window &window);
Cell findCell(std::string cell_name, std::vector<Cell> cell_list);
Cell* findCellPtr(std::string cell_name, std::vector<Cell*> cell_list);

std::vector<InsertionPoint> enumerateInsertionPoint(std::vector<Interval> &interval_vec, Window &copied_window, Cell *target_cell);
std::vector<std::vector<Queue>> createQueues(const Window &window);
bool endPointComp(EndPoint &a, EndPoint &b);
bool intervalComp(Interval &a, Interval &b);
void enumerate(int &start, int &base_row, int &cell_h_rows, int cur_idx, std::vector<InsertionPoint> &ip_vec, InsertionPoint &cur_ip, std::vector<std::vector<Queue>> &queue_array, Cell *target_cell);
int findIntervalIndex(std::vector<Interval> interval_vec, Interval target_i);
bool checkIPWidth(InsertionPoint &cur_ip, Cell *target_cell);

void legalPlacementRealization(Cell *target_cell, Window &copied_window, std::vector<Row> &row_vec, std::unordered_map<std::string, Cell> &FF_map, std::vector<std::string> &left_cell_of_target, std::vector<std::string> &right_cell_of_target, std::ofstream &result_output);
double findMinCostPlacement(std::vector<InsertionPoint> &ip_vec, Cell *target_cell, std::vector<Cell*> &cell_ptr_list);
double findPlacement(InsertionPoint &ip, Cell *target_cell, std::vector<Cell*> &cell_ptr_list);
bool cellOverlap(Cell *c1, Cell *c2);


#endif