#include "container.h"
#include <unordered_map>

bool Row::positionLegal(Cell* target_cell){
    double right_bound = start_x + site_w * site_nums;
    //out of boundary
    if(target_cell->x > right_bound || target_cell->getUpRight().x > right_bound){
        printf("%s out of bound\n", target_cell->name.c_str());
        return false;
    }
    //intersect with other cell
    for(auto &seg: this->gap_vec){
        if(intersect(seg, target_cell->getGap())){
            if(seg.status != EMPTY){
                printf("%s & %s conflict\n", seg.cell_ptr->name.c_str(), target_cell->name.c_str());
                return false;
            }
        }
    }
    return true;
}

void Row::insertCell(Cell* target_cell){
    std::vector<Gap> new_segs;
    bool placed = false;
    Gap c2p_seg = target_cell->getGap();
    for(int i=0; i<gap_vec.size(); i++){
        if(intersect(gap_vec[i], c2p_seg) && !placed){
            gap_vec[i].end_x = c2p_seg.start_x;
            if(gap_vec[i].getLength() != 0)
                new_segs.push_back(gap_vec[i]);
            new_segs.push_back(c2p_seg);

            Gap tmp;
            if(i < gap_vec.size()-1){
                tmp.start_x = c2p_seg.end_x, tmp.end_x = gap_vec[i+1].start_x;
            }
            else{
                tmp.start_x = c2p_seg.end_x, tmp.end_x = start_x + site_w * site_nums;
            }
            if(tmp.getLength() > 0)
                new_segs.push_back(tmp);
            placed = true;

        }
        else{
            if(gap_vec[i].getLength() > 0)
                new_segs.push_back(gap_vec[i]);
        }
    }
    this->gap_vec = new_segs;
}

void Row::removeCell(Cell* target_cell){
    std::vector<Gap> new_segs;
    Gap c2r_seg = target_cell->getGap();
    for(int i=0; i<gap_vec.size(); i++){
        if(intersect(gap_vec[i], c2r_seg)){
            gap_vec[i].status = EMPTY;
            gap_vec[i].cell_ptr = nullptr;
            break;
        }
    }
    for(int i=0; i<gap_vec.size(); i++){
        if(i>0){
            if(new_segs.back().status == EMPTY && gap_vec[i].status == EMPTY){
                new_segs.back().end_x = gap_vec[i].end_x;
                continue;
            }
        }
        new_segs.push_back(gap_vec[i]);
    }
    gap_vec = new_segs;
}

void Row::printGap(){
    printf("=========== Gap ===========\n");
    for(auto &s: gap_vec){
        s.print();
    }
    printf("===============================\n");
}

void Row::print(){
    printf("**************************************\n");
    printf("                row                  \n");
    printf("      origin: (%.2lf, %.2lf)          \n", start_x, start_y);
    printf("       w: %.2lf h: %.2lf  num: %d     \n", site_w, site_h, site_nums);
    printf("**************************************\n");
}

Row::Row(double s_x, double s_y, double s_w, double s_h, int s_nums){
    Gap tmp;
    start_x = s_x, start_y = s_y, site_w = s_w, site_h = s_h, site_nums = s_nums; 
    tmp.start_x = start_x, tmp.end_x = start_x + site_nums * site_w;
    gap_vec.push_back(tmp);
}


//====================================================
//                    Gap
//====================================================
Gap::Gap(){
    start_x = 0, end_x = 0;
    status = EMPTY;
    cell_ptr = nullptr;
}

Gap::Gap(double istart_x, double iend_x, int istatus, Cell* icell_ptr){
    start_x = istart_x, end_x = iend_x;
    status = istatus;
    cell_ptr = icell_ptr;
}

double Gap::getLength(){
    double res;
    res = end_x - start_x;
    return res;
}

void Gap::print(){
    std::string tmp;
    switch(status){
        case EMPTY:
            tmp = "EMPTY";
            break;
        case FIXED:
            tmp = "C";
            break;
        case NOTFIXED:
            tmp = "FF";
            break;
        default:
            tmp = "WTF";
            break;
    }
    if(status == EMPTY)
        printf("(%5s)[%.2lf, %.2lf]\n", tmp.c_str(), start_x, end_x);
    else
        printf("(%5s)[%.2lf, %.2lf]------%s\n", tmp.c_str(), start_x, end_x, cell_ptr->name.c_str());
}

//====================================================
//                   Segment
//====================================================

void Segment::clear(){
    start_x = 0, end_x = 0;
    gap_vec.clear();
    cell_reference.clear();
}

void Segment::print(){
    printf("start_x: %lf\n", start_x);
    printf("end_x: %lf\n", end_x);
    for(auto &g: gap_vec){
        g.print();    
    }
}

void Segment::updateSegment(Gap g){
    if(gap_vec.empty())
        start_x = g.start_x;
    if(end_x < g.end_x)
        end_x = g.end_x;
    gap_vec.push_back(g);
}

void Segment::clearCell(){
    //just clearing the cell placement on segment
    Gap tmp_gap(start_x, end_x, EMPTY, nullptr);
    gap_vec.clear(); 
    gap_vec.push_back(tmp_gap);
}

void Segment::insertCell(Cell *target_cell){
    std::vector<Gap> new_gap;
    bool placed = false;
    Gap c2p_g = target_cell->getGap();
    for(int i=0; i<gap_vec.size(); i++){
        if(intersect(gap_vec[i], c2p_g) && !placed){
            gap_vec[i].end_x = c2p_g.start_x;
            if(gap_vec[i].getLength() != 0)
                new_gap.push_back(gap_vec[i]);
            new_gap.push_back(c2p_g);

            //fill up the gap behind inserted cell
            Gap tmp;
            if(i < gap_vec.size()-1){
                tmp.start_x = c2p_g.end_x, tmp.end_x = gap_vec[i+1].start_x;
            }
            else{
                tmp.start_x = c2p_g.end_x, tmp.end_x = end_x;
            }
            if(tmp.getLength() > 0)
                new_gap.push_back(tmp);
            placed = true;
        }
        else{
            if(gap_vec[i].getLength() > 0)
                new_gap.push_back(gap_vec[i]);
        }
    }
    gap_vec = new_gap;
}

bool Segment::positionLegal(Cell* target_cell){
    //out of boundary
    if(target_cell->x > end_x || target_cell->getUpRight().x > end_x)
        return false;

    //intersect with other cell
    for(auto &g: gap_vec){
        if(intersect(g, target_cell->getGap())){
            if(g.status != EMPTY)
                return false;
        }
    }
    return true;
}


//====================================================
//                   Cell
//====================================================
Cell::Cell(){
    x = 0, y = 0, w = 0, h = 0; 
    name = "";
    fixed = false;
    placed = false;
}

Cell::Cell(double ix, double iy, double iw, double ih, std::string iname){
    x = ix, y = iy, w = iw, h = ih; 
    name = iname;
    fixed = false;
    placed = false;
}

Gap Cell::getGap(){
    Gap res;
    res.start_x = x;
    res.end_x = x + w;
    res.status = (fixed) ? FIXED : NOTFIXED;
    res.cell_ptr = this;
    return res;
}

Point Cell::getUpRight(){
    Point res;
    res.x = x+w, res.y = y+h;
    return res;
}

void Cell::print(){
    printf("**************************************\n");
    printf("        cell(%d,%d): %s                 \n", fixed, placed, name.c_str());
    printf("      origin: (%.2lf, %.2lf)          \n", x, y);
    printf("       w: %.2lf h: %.2lf              \n", w, h);
    printf("**************************************\n");
}

//====================================================
//                    Window
//====================================================
void Window::print(){
    int i=0;
    printf("**************************************\n");
    printf("               Window                 \n");
    printf("          start(%.0lf, %.0lf)         \n", start_x, start_y);
    printf("           w: %.0lf h: %.0lf              \n", w, h);
    for(auto &r: local_segments){
        printf("------------------row %d------------------\n", rows_in_die[i++]);
        for(auto &a: r.gap_vec){
            a.print();
        }
    }
    printf("**************************************\n");

    printf("local cells:\n");
    for(auto &lc: local_cell_list){
        lc->print();
    }
}

void Window::clear(){
    start_x = 0, start_y = 0, end_x = 0, end_y = 0;
    w = 0, h = 0;
    local_segments.clear();
    local_cell_list.clear();
    rows_in_die.clear();
}

void Window::findLocalCell(std::vector<std::string> &non_local_cell){
    for(auto &ls: local_segments){
        for(auto &g: ls.gap_vec){
            if(g.status == EMPTY)
                continue;


            bool in_local = false;
            Cell *target_cell = g.cell_ptr;
            //push cell to cell reference on seg
            ls.cell_reference.push_back(g.cell_ptr);
            //find whether already in list or not
            for(auto &lc: local_cell_list){
                if(lc->name == target_cell->name){
                    in_local = true;
                    break;
                }
            }
            if(g.cell_ptr->fixed == false && !in_local)
                local_cell_list.push_back(target_cell);
        }
    }

    //counting if all local cell has the same cell reference as their height
    std::unordered_map<std::string, int> reference_cnt;
    non_local_cell.clear();//make sure nothing from last round
    for(auto &c: local_cell_list)
        reference_cnt[c->name] = 0;

    for(auto &ls: local_segments){
        for(auto &cr: ls.cell_reference)
            reference_cnt[cr->name]++;
    }

    //record the name of non local cells
    double row_h = h/rows_in_die.size();
    for(auto &c: local_cell_list){
        if(c->h != reference_cnt[c->name] * row_h){
            non_local_cell.push_back(c->name);
        }
    }

    //if still have some problem with local cells, clear and do again
    if(non_local_cell.size() != 0){
        for(auto &ls: local_segments){
            for(auto &g: ls.gap_vec){
                for(auto &nlc: non_local_cell){
                    if(g.cell_ptr != nullptr){
                        if(g.cell_ptr->name == nlc){
                            g.cell_ptr->fixed = true;//
                        }
                    }
                }
            }
        }
        local_cell_list.clear();
        local_segments.clear();
    }


}

void Window::sortLocalCell(){
    for(int i=1; i<local_cell_list.size(); i++){
        int j = i-1;
        Cell *i_ptr = local_cell_list[i], *j_ptr = local_cell_list[j];
        //the previous list is sorted, so if bigger, then don't need to sort
        if(i_ptr->x > j_ptr->x)
            continue;
        while(j>=0){
            j_ptr = local_cell_list[j];
            if(i_ptr->x > j_ptr->x)
                break;
            local_cell_list[j+1] = local_cell_list[j];
            j--;
        }
        local_cell_list[j+1] = i_ptr;

    }
}

std::vector<Cell> Window::findLeftMost(){
    double row_h = h/rows_in_die.size();
    std::vector<int> rows_cell_on;
    std::vector<double> last_placed_x;
    std::vector<Cell> res_placement;
    std::vector<Segment> local_segments_copy;

    local_segments_copy = local_segments;

    for(auto &s: local_segments_copy)
        s.clearCell();

    //copy another cell vector
    for(auto &c: local_cell_list){
        res_placement.push_back(*c);
    }

    for(int i=0; i<rows_in_die.size(); i++){
        last_placed_x.push_back(-1);
    }

    //only can place behind cell placed before
    for(auto &c: res_placement){
        rows_cell_on.clear();
        int idx = (c.y - start_y)/row_h;
        int start_idx = idx;
        do{
            rows_cell_on.push_back(idx);
            idx++;
        }while((idx*row_h - start_idx*row_h) <= c.h - row_h);
        //find the left most position to place
        //use brute force, if row been placed, find last placed position, if not, the start of row
        double max_start = -1;
        for(int i=0; i<rows_cell_on.size(); i++){
            if(last_placed_x[rows_cell_on[i]] == -1){//this row not yet placed
                if(max_start < local_segments_copy[rows_cell_on[i]].start_x)
                    max_start = local_segments_copy[rows_cell_on[i]].start_x;
            }
            else{//has been placed before
                if(max_start < last_placed_x[rows_cell_on[i]])
                    max_start = last_placed_x[rows_cell_on[i]];

            }
        }  
        c.x = max_start;

        for(int i=0; i<rows_cell_on.size(); i++){
            local_segments_copy[rows_cell_on[i]].insertCell(&c);
            last_placed_x[rows_cell_on[i]] = max_start + c.w;
        }  


    }
    return res_placement;
}

std::vector<Cell> Window::findRightMost(){
    double row_h = h/rows_in_die.size();
    std::vector<int> rows_cell_on;
    std::vector<double> last_placed_x;
    std::vector<Cell> res_placement;
    std::vector<Segment> local_segments_copy;

    local_segments_copy = local_segments;

    for(auto &s: local_segments_copy)
        s.clearCell();

    //copy another cell vector
    for(auto &c: local_cell_list){
        res_placement.push_back(*c);
    }

    for(int i=0; i<rows_in_die.size(); i++){
        last_placed_x.push_back(start_x+w+1);
    }

    //only can place behind cell placed before, use for(i) because need to loop from behind
    for(int cell_i=res_placement.size()-1; cell_i>=0; cell_i--){
        Cell &c = res_placement[cell_i];
        //finding the rows
        int idx = (c.y - start_y)/row_h;
        int start_idx = idx;

        rows_cell_on.clear();
        do{
            rows_cell_on.push_back(idx);
            idx++;
        }while((idx*row_h - start_idx*row_h) <= c.h - row_h);

        //finding the rightmost position
        double min_end = start_x+w+1;//right outside the window
        for(int i=0; i<rows_cell_on.size(); i++){
            if(last_placed_x[rows_cell_on[i]] == start_x+w+1){//this row not yet placed
                if(min_end > local_segments_copy[rows_cell_on[i]].end_x)
                    min_end = local_segments_copy[rows_cell_on[i]].end_x;
            }
            else{//has been placed before
                if(min_end > last_placed_x[rows_cell_on[i]])
                    min_end = last_placed_x[rows_cell_on[i]];
            }
        }  
        c.x = min_end - c.w;
//k
        for(int i=0; i<rows_cell_on.size(); i++){
            local_segments_copy[rows_cell_on[i]].insertCell(&c);
            last_placed_x[rows_cell_on[i]] = min_end - c.w;
        }  
    }
    return res_placement;
}

//====================================================
//                  Insertion point 
//====================================================
void InsertionPoint::print(){
    printf("---------Insertion point------------\n");
    for(auto &i: insertion_point){
        printf("(%d: %lf, %lf, %s, %s)\n", i.row, i.left_most_pos, i.right_most_pos, i.left_cell.c_str(), i.right_cell.c_str());
    }
    printf("------------------------------------\n");
}


//====================================================
//                   Interval
//====================================================
Interval::Interval(){
    row = 0;
    left_most_pos = 0, right_most_pos = 0;
}

Interval::Interval(int irow, std::string ileft_cell, std::string iright_cell, double ileft_most_pos, double iRight_most_pos){
    row = irow;
    left_cell = ileft_cell, right_cell = iright_cell;
    left_most_pos = ileft_most_pos, right_most_pos = iRight_most_pos;
}

void Interval::print(){
    printf("*************Interval*****************\n");
    printf("(%d, %s, %lf, %s, %lf)\n", row, left_cell.c_str(), left_most_pos, right_cell.c_str(), right_most_pos);
    printf("**************************************\n");
}

bool Interval::operator==(const Interval &other_i) const {
    bool a,b,c,d,e;
    a = other_i.row == row;
    b = other_i.left_cell == left_cell;
    c = other_i.right_cell == right_cell;
    d = other_i.left_most_pos == left_most_pos;
    e = other_i.right_most_pos == right_most_pos;
    return (a&&b&&c&&d&&e);
}

//====================================================
//                  EndPoint 
//====================================================
void EndPoint::print(){
    printf("*************EndPoint*****************\n");
    printf("pos: %lf, %d\n", pos, status);
    printf("**************************************\n");
}


//====================================================
//                   Additional
//====================================================
bool intersect(Gap seg_a, Gap seg_b){
    if(seg_a.start_x < seg_b.end_x && seg_a.end_x > seg_b.start_x)
        return true;
    else
        return false;
}