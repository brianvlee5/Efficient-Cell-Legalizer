#include "function.h"
#include "container.h"
#include "inc/container.h"
#include "inc/function.h"
#include <vector>



int main(int argc, char *argv[]){

    std::string dump;//for dumping unneeded words
    int alpha, beta, die_lowLx, die_lowLy, die_upRx, die_upRy;
    std::ifstream input;
    std::ofstream output, draw_output, draw_output2, result_output;
    std::vector<Row> row_vec;
    std::unordered_map<std::string, Cell> FF_map;
    std::unordered_map<std::string, Cell> C_map;
    std::map<double, Cell*> cell_list;

//====================================================
//                   Read Input
//====================================================
    input.open(argv[1]);
    input >> dump >> alpha;
    input >> dump >> beta;
    input >> dump >> die_lowLx >> die_lowLy >> die_upRx >> die_upRy;
    readInput(input, row_vec, FF_map, C_map);
    input.close();
    srand(5487);

    initialPlacement(row_vec, FF_map, C_map);

    draw_output.open(argv[4]);//for drawing
    draw_output2.open(argv[5]);
    result_output.open(argv[3]);

    outputDrawLg(draw_output, die_lowLx, die_lowLy, die_upRx, die_upRy, FF_map, C_map);

//====================================================
//                   main
//====================================================
    Window copied_window;
    std::vector<std::vector<Queue>> test_que;
    std::vector<Interval> test_inter_vec;
    std::vector<InsertionPoint> test_ip_vec;
    std::vector<std::string> cell_to_remove;
    int times, rand_times;
    InsertionPoint test_ip;
    double test_pos;

    
    input.open(argv[2]);
    input >> dump;
    times = 0;
    while(!input.eof()){
        Cell target_cell;
        readOPT(cell_to_remove, target_cell, input);
        removeCell(cell_to_remove, row_vec, FF_map);

        rand_times = 0;//for recording random times
        while(1){
            copied_window.clear();
            copyWindow(&target_cell, copied_window, row_vec, FF_map);

            test_inter_vec = listIntervals(copied_window);
            for(auto &i: test_inter_vec){
                if(i.right_most_pos - i.left_most_pos < 0){
                    i.print();
                    exit(-2);
                }
            }

            test_ip_vec = enumerateInsertionPoint(test_inter_vec, copied_window, &target_cell);
            if(test_ip_vec.size() != 0){
                break;
            }
            randomRelocateCell(target_cell, row_vec, rand_times);      
            rand_times++;
        }

        test_pos = findPlacement(test_ip_vec[0], &target_cell, copied_window.local_cell_list);

        //prepare for legal placement realization
        target_cell.x = test_pos;
        target_cell.y = copied_window.start_y + test_ip_vec[0].insertion_point[0].row*row_vec[0].site_h;//need to change the y placement of target cell

        FF_map[target_cell.name] = target_cell;//update ffmap: insert new cell
        std::vector<std::string> left_cell_of_target, right_cell_of_target;
        for(auto i: test_ip_vec[0].insertion_point){
            left_cell_of_target.push_back(i.left_cell);
            right_cell_of_target.push_back(i.right_cell);
        }

        legalPlacementRealization(&FF_map[target_cell.name], copied_window, row_vec, FF_map, left_cell_of_target, right_cell_of_target, result_output);//use ffmap for target cell because the pointer of row gap has to point to cell in ffmap
        input >> dump;//prepare for next round
        if(++times % 100 == 0)
            printf("%d cells placed\n", times);
    }
    outputDrawLg(draw_output2, die_lowLx, die_lowLy, die_upRx, die_upRy, FF_map, C_map);

    return 0;
}