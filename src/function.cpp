#include "function.h"
#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <random>

//====================================================
//              Additional function  
//====================================================

struct cmpByCellArea{
    inline bool operator()(Cell*& a, Cell*& b) const {
        double a_area = a->w * a->h;
        double b_area = b->w * b->h;
        return a_area > b_area;
    }
};

struct cmpByCellX{
    inline bool operator()(Cell*& a, Cell*& b) const {
        return a->x < b->x;
    }
};

void findRowsOn(Cell *cell_ptr, std::vector<Row> &row_vec, std::vector<int> &y_rows){
    double row_h = row_vec[0].site_h;
    int row_y_idx = (cell_ptr->y - row_vec[0].start_y)/row_h;//find where the start of c2p belong
    y_rows.clear();

    //do while row index still intersects c2p
    while((row_y_idx * row_h) + row_vec[0].start_y < cell_ptr->getUpRight().y){
        y_rows.push_back(row_y_idx);
        row_y_idx++;
    }

}


bool inBound(Cell *cell_ptr, Window &copied_window){
    if(cell_ptr->getUpRight().x > copied_window.end_x || cell_ptr->x < copied_window.start_x) 
        return false;
    if(cell_ptr->getUpRight().y > copied_window.end_y || cell_ptr->y < copied_window.start_y) 
        return false;
    return true;
}

//====================================================
//                 Main flow
//====================================================

void readInput(std::ifstream &input, std::vector<Row> &row_vec, std::unordered_map<std::string, Cell> &FF_map, std::unordered_map<std::string, Cell> &C_map){
    std::string type, dump;
    //uses the first letter to decide whether a cell is fixed(C) or not(F)
    while(input >> type){
        if(type[0] == 'F'){//FF
            Cell ff_temp;
            ff_temp.name = type;
            ff_temp.fixed = false;
            input >> ff_temp.x >> ff_temp.y >> ff_temp.w >> ff_temp.h >> dump;
            FF_map[ff_temp.name] = ff_temp;
        }
        else if(type[0] == 'C'){//C
            Cell c_temp;
            c_temp.name = type;
            c_temp.fixed = true;
            input >> c_temp.x >> c_temp.y >> c_temp.w >> c_temp.h >> dump;
            C_map[c_temp.name] = c_temp;
        }
        else{
            double start_x, start_y, site_w, site_h, site_nums;
            input >> start_x >> start_y >> site_w >> site_h >> site_nums;
            Row row_tmp(start_x, start_y, site_w, site_h, site_nums);
            row_vec.push_back(row_tmp);
        }
    }
}

void initialPlacement(std::vector<Row> &row_vec, std::unordered_map<std::string, Cell> &FF_map, std::unordered_map<std::string, Cell> &C_map){
    std::vector<Cell*> cell_unplaced;
    for(auto &c : FF_map){
        simplePlace(&c.second, row_vec, cell_unplaced);
    }

    for(auto &c : C_map){
        simplePlace(&c.second, row_vec, cell_unplaced);
    }

}

//reading the optimization instructions
void readOPT(std::vector<std::string> &cell_to_remove, Cell &target_cell, std::ifstream &input){
        std::string cell_str;
        double x, y, w, h;

        while(1){
            input >> cell_str;
            if(cell_str == "-->")//finished listing cell to remove
                break;
            cell_to_remove.push_back(cell_str);
        }

        input >> cell_str >> x >> y >> w >> h;
        target_cell.name = cell_str, target_cell.x = x, target_cell.y = y, target_cell.w = w, target_cell.h = h;
        target_cell.fixed = false;
        target_cell.placed = false;
}

//removing cells to merge in opt
void removeCell(std::vector<std::string> &cell_to_remove, std::vector<Row> &row_vec, std::unordered_map<std::string, Cell> &FF_map){
    for(auto &c2r_name: cell_to_remove){
        Cell *c2r_ptr = &FF_map[c2r_name];
        std::vector<int> y_rows;
        findRowsOn(c2r_ptr, row_vec, y_rows);
        for(auto &r_idx: y_rows){
            row_vec[r_idx].removeCell(c2r_ptr);
        }
        FF_map.erase(c2r_name);
    }
}

void randomRelocateCell(Cell &target_cell, std::vector<Row> &row_vec, int &rand_times){
    int x_rand, y_rand;
    bool x_neg, y_neg, xory;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis_x(0, row_vec[0].site_nums - 1);
    std::uniform_int_distribution<> dis_y(0, row_vec.size() - 1);

    srand(5487);
    x_rand = WINDOW_W_SIZE;
    y_rand = WINDOW_H_SIZE;
    x_neg = rand()%2;
    y_neg = rand()%2;


    if(rand_times < 100){
        if(x_neg)
            target_cell.x -= x_rand * target_cell.w;
        else
            target_cell.x += x_rand * target_cell.w;

        if(y_neg)
            target_cell.y -= y_rand * row_vec[0].site_h;
        else
            target_cell.y += y_rand * row_vec[0].site_h;
    }
    else{
        target_cell.x = dis_x(gen) * row_vec[0].site_w + row_vec[0].start_x;
        target_cell.y = dis_y(gen) * row_vec[0].site_h + row_vec[0].start_y;
    }

    //out of bound control
    while(target_cell.x < row_vec[0].start_x)
        target_cell.x += row_vec[0].site_w;

    while(target_cell.x > row_vec[0].start_x + (row_vec[0].site_nums-2) * row_vec[0].site_w)
        target_cell.x -= row_vec[0].site_w;

    while(target_cell.y < row_vec[0].start_y)
        target_cell.y += row_vec[0].site_h;

    while(target_cell.y > row_vec[row_vec.size()-1].start_y)
        target_cell.y -= row_vec[0].site_h;
    
}

//====================================================
//                Placing method 
//====================================================


void simplePlace(Cell *cell_ptr, std::vector<Row> &row_vec, std::vector<Cell*> &cell_unplaced){
    std::vector<int> y_rows;
    double row_h = row_vec[0].site_h;
    int row_y_idx = (cell_ptr->y - row_vec[0].start_y)/row_h;//find where the start of c2p belong
    bool legal = true;
    double legal_x, legal_y;
    cell_ptr->placed = false;


    //if original placement out of bound
    while(cell_ptr->getUpRight().y > row_vec.back().start_y + row_vec.back().site_h){
        cell_ptr->y -= row_h;
    }

    while(cell_ptr->y < row_vec[0].start_y){
        cell_ptr->y += row_h;
    }

    row_y_idx = (cell_ptr->y - row_vec[0].start_y)/row_h;

    //do while row index still intersects c2p
    while((row_y_idx * row_h) + row_vec[0].start_y < cell_ptr->getUpRight().y){
        if(!row_vec[row_y_idx].positionLegal(cell_ptr))
            legal = false;
        y_rows.push_back(row_y_idx);
        row_y_idx++;
    }


    bool found;
    if(!legal){
        
        Gap place_candidate;
        found = false;
        for(auto &gap: row_vec[y_rows[0]].gap_vec){
            if(gap.getLength() >= cell_ptr->w && gap.status == EMPTY){
                place_candidate = gap;
                for(auto &i : y_rows){
                    found = false;
                    for(auto &s: row_vec[i].gap_vec){
                        double inter_start_x, inter_end_x;//find the intersected gap
                        inter_start_x = (s.start_x > place_candidate.start_x) ? s.start_x : place_candidate.start_x;
                        inter_end_x = (s.end_x < place_candidate.end_x) ? s.end_x : place_candidate.end_x;
                        if((inter_end_x - inter_start_x > cell_ptr->w) && s.status == EMPTY){
                            //s.print();
                            place_candidate.start_x = inter_start_x;
                            place_candidate.end_x = inter_end_x;
                            found = true;
                            break;
                        }
                    }
                    if(place_candidate.getLength() < cell_ptr->w || found == false){//gap is too small or didn't found
                        found = false;
                        break;
                    }
                }
            }
            if(found == true){
                cell_ptr->x = place_candidate.start_x;
                for(auto &r: y_rows)
                    row_vec[r].insertCell(cell_ptr);
                cell_ptr->placed = true;
                return;
            }
        }
        cell_unplaced.push_back(cell_ptr);
    }
    else{
        for(auto &r: y_rows)
            row_vec[r].insertCell(cell_ptr);
        cell_ptr->placed = true;
        return;
    }
}


//====================================================
//                   Output
//====================================================

void outputDrawLg(std::ofstream &draw_output, double die_lowLx, double die_lowLy, double die_upRx, double die_upRy, std::unordered_map<std::string, Cell> &FF_map, std::unordered_map<std::string, Cell> &C_map){
    draw_output << "DieSize " << std::fixed << std::setprecision(0) << die_lowLx << " " << die_lowLy << " " << die_upRx << " " << die_upRy << "\n";
    for(auto &c : FF_map){
        auto f = c.second;
        if(f.placed)
            draw_output << f.name << " " << std::fixed << std::setprecision(0) << f.x << " " << f.y << " " << f.w << " " << f.h << " NOTFIX\n";
    }

    for(auto &c : C_map){
        auto f = c.second;
        if(f.placed)
            draw_output << f.name << " " << std::fixed << std::setprecision(0) << f.x << " " << f.y << " " << f.w << " " << f.h << " FIX\n";
    }
    printf("Finish output .drawlg\n");
}

void outputResult(std::ofstream &result_output, int alpha, int beta, double die_lowLx, double die_lowLy, double die_upRx, double die_upRy, std::unordered_map<std::string, Cell> &FF_map, std::unordered_map<std::string, Cell> &C_map, std::vector<Row> &row_vec){
    result_output << "Alpha " << alpha << "\n";
    result_output << "Beta " << beta << "\n";
    result_output << "DieSize " << std::fixed << std::setprecision(0) << die_lowLx << " " << die_lowLy << " " << die_upRx << " " << die_upRy << "\n";
    for(auto &c : FF_map){
        auto f = c.second;
        if(f.placed)
            result_output << f.name << " " << std::fixed << std::setprecision(0) << f.x << " " << f.y << " " << f.w << " " << f.h << " NOTFIX\n";
    }

    for(auto &c : C_map){
        auto f = c.second;
        if(f.placed)
            result_output << f.name << " " << std::fixed << std::setprecision(0) << f.x << " " << f.y << " " << f.w << " " << f.h << " FIX\n";
    }

    for(auto &r : row_vec){
        result_output << "PlacementRows" << " " << std::fixed << std::setprecision(0) << r.start_x << " " << r.start_y << " " << r.site_w << " " << r.site_h << " " << r.site_nums << "\n";
    }
    printf("Finish output .result\n");

}



//====================================================
//                  copy window 
//====================================================

void copyWindow(Cell *target_cell, Window &copied_window, std::vector<Row> &row_vec, std::unordered_map<std::string, Cell> &FF_map){
    //decide the windows x and y by the cell's coordinate
    int x_size = WINDOW_W_SIZE, y_size = WINDOW_H_SIZE;
    copied_window.start_x = target_cell->x - x_size* target_cell->w, copied_window.end_x = target_cell->getUpRight().x + x_size* target_cell->w;
    copied_window.start_y = target_cell->y - y_size* target_cell->h, copied_window.end_y = target_cell->getUpRight().y + y_size* target_cell->h;

    std::vector<int> y_rows;

    //adjust if out of bounds
    while(copied_window.start_y < row_vec[0].start_y){
        copied_window.start_y += row_vec[0].site_h;
    }

    while(copied_window.start_x < row_vec[0].start_x){
        copied_window.start_x += row_vec[0].site_w;
    }

    while(copied_window.end_y > row_vec.back().start_y){
        copied_window.end_y -= row_vec[0].site_h;
    }

    while(copied_window.end_x > row_vec[0].start_x + row_vec[0].site_w * row_vec[0].site_nums){
        copied_window.end_x -= row_vec[0].site_w;
    }

    copied_window.w = copied_window.end_x - copied_window.start_x;
    copied_window.h = copied_window.end_y - copied_window.start_y;

    //find the rows the window is on
    double row_h = row_vec[0].site_h;
    int row_y_idx = (copied_window.start_y - row_vec[0].start_y)/row_h;//find where the start of c2p belong

    //do while row index still intersects window
    while((row_y_idx * row_h) + row_vec[0].start_y < copied_window.end_y){
        y_rows.push_back(row_y_idx);
        row_y_idx++;
    }
    copied_window.rows_in_die = y_rows;


    Gap tmp, window_gap;
    int site_nums = copied_window.w/row_vec[0].site_w;
    window_gap.start_x = copied_window.start_x;
    window_gap.end_x = copied_window.end_x;

    //if found cell that shouldn't be local cell in local cell list, change the gap to FIXED and refind local segments
    std::vector<std::string> non_local_cell, cell_to_restore;
    while(1){
        for(auto &r: y_rows){
            Segment local_seg;
            local_seg = findLocalSegment(row_vec[r], copied_window.start_x, copied_window.start_y, copied_window.w, copied_window.h);
            local_seg.r = r - y_rows[0];
            copied_window.local_segments.push_back(local_seg);
        }
        copied_window.findLocalCell(non_local_cell);
        if(non_local_cell.size() == 0)
            break;
        else{
            for(auto &s: non_local_cell){
                cell_to_restore.push_back(s);
            }
        }
    }

    //restore the cells changed to fixed
    for(auto c2r: cell_to_restore){
        FF_map[c2r].fixed = false;
    }

}

Segment findLocalSegment(Row row, double start_x, double start_y, double w, double h){
    std::vector<Segment> seg_vec;
    Segment tmp_seg;
    double end_x = start_x + w;

    double current_x = start_x;
    for(auto &g: row.gap_vec){
        Gap tmp_gap = g;
        //go to the gap that is in the range of window
        if(g.end_x <= start_x)
            continue;
        //end if gap is out of window
        if(g.start_x >= end_x)
            break;

        //cut the gap if it's empty and out of bound
        if(g.start_x < start_x && g.end_x > start_x && g.status == EMPTY)
            tmp_gap.start_x = start_x;

        if(g.start_x < end_x && g.end_x > end_x && g.status == EMPTY)
            tmp_gap.end_x = end_x;


        //create new segment if encounter fixed cell or cell outside
        if(g.status == EMPTY)
            tmp_seg.updateSegment(tmp_gap);
        else{
            if(cellInWindow(g.cell_ptr, start_x, start_y, w, h) && g.cell_ptr->fixed == false){
                tmp_seg.updateSegment(tmp_gap);
            }
            else{
                if(!tmp_seg.gap_vec.empty())
                    seg_vec.push_back(tmp_seg);
                tmp_seg.clear();
            }
        }
    }
    if(!tmp_seg.gap_vec.empty())
        seg_vec.push_back(tmp_seg);

    //finding the seg that's closest to the middle
    double window_mid = (start_x + end_x)/2;
    double min_dist = INT_MAX; 
    Segment res_seg;
    for(auto &s: seg_vec){
        double seg_mid = (s.start_x + s.end_x)/2;
        if(abs(window_mid - seg_mid) < min_dist){
            min_dist = abs(window_mid - seg_mid);
            res_seg = s;
        }
    }
    return res_seg;

}

bool cellInWindow(Cell *target_cell, double window_start_x, double window_start_y, double window_w, double window_h){
    if(target_cell->x < window_start_x || target_cell->y < window_start_y || target_cell->getUpRight().x > window_start_x + window_w || target_cell->getUpRight().y > window_start_y + window_h){
        return false;
    }
    else
        return true;
}

//====================================================
//                  List interval
//====================================================

std::vector<Interval> listIntervals(Window &window){
    std::vector<Cell> left_most_placement, right_most_placement;
    std::vector<Interval> res_intervals;
    
    window.sortLocalCell();
    left_most_placement = window.findLeftMost();
    right_most_placement = window.findRightMost();

    for(auto &seg: window.local_segments){
        if(seg.cell_reference.empty()){//no cell in seg then the interval is whole seg
            Interval tmp_inter;
            tmp_inter.row = seg.r;
            tmp_inter.left_cell = "Left";
            tmp_inter.right_cell = "Right";
            tmp_inter.left_most_pos = seg.start_x;
            tmp_inter.right_most_pos = seg.end_x;
            res_intervals.push_back(tmp_inter);
        }
        else{
            for(int i=0; i<seg.gap_vec.size(); i++){
                Interval tmp_inter;
                if(seg.gap_vec[i].status != EMPTY){
                    if(seg.gap_vec[i].start_x == seg.start_x){
                        std::string right_cell_name = seg.gap_vec[i].cell_ptr->name;
                        tmp_inter.row = seg.r;
                        tmp_inter.left_cell = "Left";
                        tmp_inter.right_cell = right_cell_name;
                        tmp_inter.left_most_pos = seg.start_x;
                        tmp_inter.right_most_pos = findCell(right_cell_name, right_most_placement).x;
                        res_intervals.push_back(tmp_inter);
                    }
                    else if(seg.gap_vec[i].end_x == seg.end_x){//the space between last cell(on the right edge of seg) and right edge
                        std::string left_cell_name = seg.gap_vec[i].cell_ptr->name;
                        tmp_inter.row = seg.r;
                        tmp_inter.left_cell = left_cell_name;
                        tmp_inter.right_cell = "Right";
                        tmp_inter.left_most_pos = findCell(left_cell_name, left_most_placement).getUpRight().x;
                        tmp_inter.right_most_pos = seg.end_x;
                        res_intervals.push_back(tmp_inter);
                    }
                }
                else{
                    std::string left_cell_name, right_cell_name;
                    tmp_inter.row = seg.r;
                    //if space not on edge
                    if(seg.gap_vec[i].start_x != seg.start_x){
                        left_cell_name = seg.gap_vec[i-1].cell_ptr->name;
                        tmp_inter.left_most_pos = findCell(left_cell_name, left_most_placement).getUpRight().x;

                    }
                    else{
                        left_cell_name = "Left";
                        tmp_inter.left_most_pos = seg.start_x;
                    }

                    if(seg.gap_vec[i].end_x != seg.end_x){
                        right_cell_name = seg.gap_vec[i+1].cell_ptr->name;
                        tmp_inter.right_most_pos = findCell(right_cell_name, right_most_placement).x;
                    }
                    else{
                        right_cell_name = "Right";
                        tmp_inter.right_most_pos = seg.end_x;
                    }

                    tmp_inter.left_cell = left_cell_name;
                    tmp_inter.right_cell = right_cell_name;
                    res_intervals.push_back(tmp_inter);
                }
            }
        }
    }

    return res_intervals;
}

Cell findCell(std::string cell_name, std::vector<Cell> cell_list){
    Cell res;
    for(auto &c: cell_list){
        if(c.name == cell_name){
            res = c;
            return res;
        }
    }
    return res;
}

Cell* findCellPtr(std::string cell_name, std::vector<Cell*> cell_list){
    Cell *res = nullptr;
    for(auto &c: cell_list){
        if(c->name == cell_name){
            res = c;
            return res;
        }
    }
    return res;
}

//====================================================
//           Enumerate insertion point
//====================================================

std::vector<InsertionPoint> enumerateInsertionPoint(std::vector<Interval> &interval_vec, Window &copied_window, Cell *target_cell){
    std::vector<InsertionPoint> res_insert_point;
    std::vector<std::vector<Queue>> queue_array;
    std::vector<EndPoint> endpoint_vec;

    queue_array = createQueues(copied_window);
    for(auto &i: interval_vec){
        EndPoint start, end;
        start.pos = i.left_most_pos, start.status = START, start.original_interval = &i;
        end.pos = i.right_most_pos, end.status = END, end.original_interval = &i;
        endpoint_vec.push_back(start);
        endpoint_vec.push_back(end);
    }

    std::sort(endpoint_vec.begin(), endpoint_vec.end(), endPointComp);

    //finding all possible insertion points
    for(auto &ep: endpoint_vec){
        int scan_top, scan_bottom;//the starting and ending rows of scan window
        int cell_h_rows = target_cell->h/(copied_window.h/copied_window.rows_in_die.size());
        Interval *original_interval = ep.original_interval;
        int original_row = ep.original_interval->row;//the original row to place
        Cell *left_cell = findCellPtr(ep.original_interval->left_cell, copied_window.local_cell_list);//just copy, cuz just need row
        InsertionPoint cur_ip;

        if(ep.status == START){//only check each interval once
            scan_top = std::min((int)copied_window.rows_in_die.size()-1, ep.original_interval->row + cell_h_rows - 1);
            scan_bottom = std::max(0, (int)ep.original_interval->row - cell_h_rows + 1);
            cur_ip.insertion_point.push_back(*original_interval);
            for(int window_idx=scan_top; window_idx-cell_h_rows+1>=scan_bottom; window_idx--){//use a cell size scan window to scan from top to bottom
                enumerate(window_idx, original_row, cell_h_rows, window_idx, res_insert_point, cur_ip, queue_array, target_cell);
            }
            cur_ip.insertion_point.pop_back();
        }

        if(ep.status == START){//if endpoint is start, insert to queue
            for(int i=0; i<queue_array.size(); i++){
                if(i != original_row)
                    queue_array[i][original_row].candidate_intervals.push_back(*original_interval);
            }
        }
        else{//pop the interval
            for(int i=0; i<queue_array.size(); i++){
                if(i != original_row){
                    int erase_idx = findIntervalIndex(queue_array[i][original_row].candidate_intervals, *original_interval);
                    if(erase_idx >= 0)//if not found, erase_idx will be -1
                        queue_array[i][original_row].candidate_intervals.erase(queue_array[i][original_row].candidate_intervals.begin()+erase_idx);
                }
            }
        }
    }

    //final sort the intervals in row order
    for(auto &ip: res_insert_point)
        std::sort(ip.insertion_point.begin(), ip.insertion_point.end(), intervalComp);
    
    

    return res_insert_point;
}

std::vector<std::vector<Queue>> createQueues(const Window &window){
    std::vector<std::vector<Queue>> res_que;
    for(int i=0; i<window.rows_in_die.size(); i++){
        std::vector<Queue> tmp_que_vec;
        for(int j=0; j<window.rows_in_die.size(); j++){
            Queue tmp_que;
            tmp_que.first_d = i;
            tmp_que.second_d = j;
            tmp_que_vec.push_back(tmp_que);
        }
        res_que.push_back(tmp_que_vec);
    }

    return res_que;
}

bool endPointComp(EndPoint &a, EndPoint &b){
    return (a.pos < b.pos);
}

bool intervalComp(Interval &a, Interval &b){
    return (a.row < b.row);
}

void enumerate(int &start, int &base_row, int &cell_h_rows, int cur_idx, std::vector<InsertionPoint> &ip_vec, InsertionPoint &cur_ip, std::vector<std::vector<Queue>> &queue_array, Cell *target_cell){
    //if vector size is smaller than zero, comparing to an int will cause error, cuz size is a unsigned int

    if(cur_idx == base_row && start - cur_idx + 1 == cell_h_rows){//base row is the last row of scan window
        if(checkIPWidth(cur_ip, target_cell))//only push ip to answer if largest common width is enough
            ip_vec.push_back(cur_ip);
        return;
    }

    if(cur_idx == base_row)//skip base row
        cur_idx--;


    //traversing each candidate interval
    for(auto &ci: queue_array[base_row][cur_idx].candidate_intervals){
        //compair the interval to place and all interval in insetion point, if conflict, continue to next candidate
        bool conflict = false;
        for(int j=0; j<(int)cur_ip.insertion_point.size(); j++){
            if(ci.left_cell == cur_ip.insertion_point[j].right_cell || cur_ip.insertion_point[j].left_cell == ci.right_cell){
                conflict = true;
                break;
            }
        }
        if(conflict)
            continue; 

        cur_ip.insertion_point.push_back(ci);
        if(start - cur_idx + 1 == cell_h_rows && (int)cur_ip.insertion_point.size() == cell_h_rows){//if scan the whole cell height and cur_ip has same height as cell
            if(checkIPWidth(cur_ip, target_cell))
                ip_vec.push_back(cur_ip);
        }
        else{
            int next_idx = cur_idx-1;
            enumerate(start, base_row, cell_h_rows, next_idx, ip_vec, cur_ip, queue_array, target_cell);
        }
        cur_ip.insertion_point.pop_back();
    }

    return;
}

int findIntervalIndex(std::vector<Interval> interval_vec, Interval target_i){
    for(int i=0; i<interval_vec.size(); i++){
        if(interval_vec[i] == target_i)
            return i;
    }    
    return -1;
}

bool checkIPWidth(InsertionPoint &cur_ip, Cell *target_cell){
    int left, right;
    left = cur_ip.insertion_point[0].left_most_pos;
    right = cur_ip.insertion_point[0].right_most_pos;

    for(auto &i: cur_ip.insertion_point){
        if(i.left_most_pos > left)
            left = i.left_most_pos;
        if(i.right_most_pos < right)
            right = i.right_most_pos;
    }

    if(right - left < target_cell->w)//if the smallest common width is smaller than cell width
        return false;
    else
        return true;
}

double findMinCostPlacement(std::vector<InsertionPoint> &ip_vec, Cell *target_cell, std::vector<Cell*> &cell_list){
    double min_cost_pos;
    for(auto &i: ip_vec) ;
    return min_cost_pos;
}

double findPlacement(InsertionPoint &ip, Cell *target_cell, std::vector<Cell*> &cell_ptr_list){
    std::vector<double> crit_pos_vec;
    double left_crit, right_crit, median;
    double left_most = ip.insertion_point[0].left_most_pos, right_most = ip.insertion_point[0].right_most_pos;
    //finding the most left and right the cell can place
    for(auto &i: ip.insertion_point){
        if(left_most < i.left_most_pos)
            left_most = i.left_most_pos;
        if(right_most > i.right_most_pos)
            right_most = i.right_most_pos;
    }

    //actually finding the placement
    for(auto &i: ip.insertion_point){
        Cell *left_cell_ptr, *right_cell_ptr;
        
        if(i.left_cell == "Left"){//if left cell is left, original placement is ok, but can't exceed interval bound
            left_crit = target_cell->x;
        }
        else{
            left_cell_ptr = findCellPtr(i.left_cell, cell_ptr_list);
            left_crit = left_cell_ptr->getUpRight().x;
        }

        if(i.right_cell == "Right"){
            right_crit = target_cell->x;
        }
        else{
            right_cell_ptr = findCellPtr(i.right_cell, cell_ptr_list);
            right_crit = right_cell_ptr->x - target_cell->w;
        }

        if(left_crit < left_most)
            left_crit = left_most;
        else if(left_crit + target_cell->w > right_most)
            left_crit = right_most - target_cell->w;

        if(right_crit < left_most)
            right_crit = left_most;
        else if(right_crit + target_cell->w > right_most)
            right_crit = right_most - target_cell->w;

        crit_pos_vec.push_back(left_crit);
        crit_pos_vec.push_back(right_crit);
    }
    std::sort(crit_pos_vec.begin(), crit_pos_vec.end());
    median = crit_pos_vec[(int)crit_pos_vec.size()/2];
    return median;
}

void legalPlacementRealization(Cell *target_cell, Window &copied_window, std::vector<Row> &row_vec, std::unordered_map<std::string, Cell> &FF_map, std::vector<std::string> &left_cell_of_target, std::vector<std::string> &right_cell_of_target, std::ofstream &result_output){
    std::vector<Cell*> unplaced_cell_left, unplaced_cell_right;
    std::unordered_map<std::string, Cell> origin_pos;
    double mid_tar = target_cell->x + target_cell->w/2, mid_lc;//always compare with target cell, if right of target cell, then you can only move right
    unplaced_cell_left.push_back(target_cell);
    //loop until all cells' position are determined
    while(!unplaced_cell_left.empty()){
        Cell *ct;
        ct = unplaced_cell_left[unplaced_cell_left.size()-1];//make ct 
        ct->placed = false;
        unplaced_cell_left.pop_back();
        if(ct == target_cell){
            for(auto &lcot_name: left_cell_of_target){
                if(lcot_name != "Left"){
                    Cell *lcot_ptr = findCellPtr(lcot_name, copied_window.local_cell_list);//left cell of target must be local cell
                    if(lcot_ptr->x > ct->x - lcot_ptr->w){
                        if (origin_pos.find(lcot_name) == origin_pos.end()){//only add to it once, just record the first place
                            origin_pos[lcot_name] = *lcot_ptr;//record the original placement for erase
                        }
                        lcot_ptr->x = ct->x - lcot_ptr->w;
                        unplaced_cell_left.push_back(lcot_ptr);
                        FF_map[lcot_name].x = lcot_ptr->x;//modify the original cell position
                    }
                }
            }
            left_cell_of_target.clear();//clear for next round
        }
        else{
            //first find the rows ct is on in window
            int idx = (ct->y - copied_window.start_y)/row_vec[0].site_h;
            int start_idx = idx;
            std::vector<int> rows_cell_on;
            do{
                rows_cell_on.push_back(idx);
                idx++;
            }while((idx*row_vec[0].site_h - start_idx*row_vec[0].site_h) <= ct->h - row_vec[0].site_h);

            //find all the left neighbor cells for each row
            for(auto &r_idx: rows_cell_on){
                //find gap idx in segment
                for(int i=0; i<copied_window.local_segments[r_idx].gap_vec.size(); i++){
                    Gap &g = copied_window.local_segments[r_idx].gap_vec[i];
                    if(g.status != EMPTY && g.cell_ptr->name == ct->name){
                        for(int j=i-1; j>=0; j--){
                            Gap &g2 = copied_window.local_segments[r_idx].gap_vec[j];
                            if(g2.status != EMPTY){
                                bool pushed = false;
                                for(auto &lcot: left_cell_of_target){
                                    if(lcot == g2.cell_ptr->name)
                                        pushed = true;
                                }
                                if(!pushed){//make sure not in left cell of target
                                    left_cell_of_target.push_back(g2.cell_ptr->name);
                                }
                                break;
                            }
                        }
                        break;
                    }
                }
            }
            for(auto &lcot_name: left_cell_of_target){
                Cell *lcot_ptr = findCellPtr(lcot_name, copied_window.local_cell_list);//left cell of target must be local cell
                if(lcot_ptr->x > ct->x - lcot_ptr->w){
                    if (origin_pos.find(lcot_name) == origin_pos.end()){//only add to it once, just record the first place
                        origin_pos[lcot_name] = *lcot_ptr;//record the original placement for erase
                    }
                    lcot_ptr->x = ct->x - lcot_ptr->w;
                    unplaced_cell_left.push_back(lcot_ptr);
                    FF_map[lcot_ptr->name].x = lcot_ptr->x;//modify the original cell position
                }
            }
            left_cell_of_target.clear();//clear for next round
        }
    }

    //deal with right cells
    unplaced_cell_right.push_back(target_cell);
    while(!unplaced_cell_right.empty()){
        Cell *ct;
        ct = unplaced_cell_right[unplaced_cell_right.size()-1];//make ct 
        ct->placed = false;
        unplaced_cell_right.pop_back();
        if(ct == target_cell){
            for(auto &rcot_name: right_cell_of_target){
                if(rcot_name != "Right"){
                    Cell *rcot_ptr = findCellPtr(rcot_name, copied_window.local_cell_list);//left cell of target must be local cell
                    if(rcot_ptr->x < ct->x + ct->w){
                        if (origin_pos.find(rcot_name) == origin_pos.end()){//only add to it once, just record the first place
                            origin_pos[rcot_name] = *rcot_ptr;//record the original placement for erase
                        }
                        rcot_ptr->x = ct->x + ct->w;
                        unplaced_cell_right.push_back(rcot_ptr);
                        FF_map[rcot_name].x = rcot_ptr->x;//modify the original cell position
                    }
                }
            }
            right_cell_of_target.clear();//clear for next round
        }
        else{
            //first find the rows ct is on in window
            int idx = (ct->y - copied_window.start_y)/row_vec[0].site_h;
            int start_idx = idx;
            std::vector<int> rows_cell_on;
            do{
                rows_cell_on.push_back(idx);
                idx++;
            }while((idx*row_vec[0].site_h - start_idx*row_vec[0].site_h) <= ct->h - row_vec[0].site_h);

            //find all the left neighbor cells
            for(auto &r_idx: rows_cell_on){
                //find gap idx in segment
                for(int i=0; i<copied_window.local_segments[r_idx].gap_vec.size(); i++){
                    Gap &g = copied_window.local_segments[r_idx].gap_vec[i];
                    if(g.status != EMPTY && g.cell_ptr->name == ct->name){
                        for(int j=i+1; j<copied_window.local_segments[r_idx].gap_vec.size(); j++){
                            Gap &g2 = copied_window.local_segments[r_idx].gap_vec[j];
                            if(g2.status != EMPTY){
                                bool pushed = false;
                                for(auto &rcot: right_cell_of_target){
                                    if(rcot == g2.cell_ptr->name)
                                        pushed = true;
                                }
                                if(!pushed){//make sure not in left cell of target
                                    right_cell_of_target.push_back(g2.cell_ptr->name);
                                }
                                break;
                            }
                        }
                        break;
                    }
                }
            }

            for(auto &rcot_name: right_cell_of_target){
                Cell *rcot_ptr = findCellPtr(rcot_name, copied_window.local_cell_list);//left cell of target must be local cell
                if(rcot_ptr->x < ct->x + ct->w){
                    if (origin_pos.find(rcot_name) == origin_pos.end()){//only add to it once, just record the first place
                        origin_pos[rcot_name] = *rcot_ptr;//record the original placement for erase
                    }
                    rcot_ptr->x = ct->x + ct->w;
                    unplaced_cell_right.push_back(rcot_ptr);
                    FF_map[rcot_ptr->name].x = rcot_ptr->x;//modify the original cell position
                }
            }
            right_cell_of_target.clear();//clear for next round
        }
    }

    //first remove all, then place to prevent collision
    for(auto &lc: copied_window.local_cell_list){
        std::vector<int> y_rows;
        if(lc->placed == false){
            findRowsOn(&origin_pos[lc->name], row_vec, y_rows);
            for(auto &r: y_rows){
                row_vec[r].removeCell(&origin_pos[lc->name]);
            }
        }
    }

    for(auto &lc: copied_window.local_cell_list){
        std::vector<int> y_rows;
        if(lc->placed == false){
            findRowsOn(lc, row_vec, y_rows);
            for(auto &r: y_rows){
                row_vec[r].insertCell(lc);
            }
            lc->placed = true;
        }
    }

    std::vector<int> y_rows;
    findRowsOn(target_cell, row_vec, y_rows);
    for(auto &r: y_rows){
        if(row_vec[r].positionLegal(target_cell))
            row_vec[r].insertCell(target_cell);
        else{
            printf("****************************************\n");
            printf("row %d:%s placement illegal\n", r, target_cell->name.c_str());
            printf("****************************************\n");
            exit(-1);
        }
    }
    target_cell->placed = true;
    
    //output the result for checker
    result_output << std::fixed << std::setprecision(0) << target_cell->x << " " << target_cell->y << "\n";
    result_output << std::fixed << std::setprecision(0) << origin_pos.size() << "\n";
    for(auto &op: origin_pos){
        result_output << op.first << " " << std::fixed << std::setprecision(0) << FF_map[op.first].x << " " << FF_map[op.first].y << "\n";
    }

}

bool cellOverlap(Cell *c1, Cell *c2){
    bool vertical_overlap, horizontal_overlap;
    vertical_overlap = !(c1->getUpRight().x <= c2->x || c1->x >= c2->getUpRight().x);
    horizontal_overlap = !(c1->getUpRight().y <= c2->y || c1->y >= c2->getUpRight().y);
    return vertical_overlap && horizontal_overlap;
}