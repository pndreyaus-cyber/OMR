#ifndef TABLE_H
#define TABLE_H
#include <vector>

class Table{
public:
    std::vector<std::vector<bool>> table;
    int rows;
    int cols;
    
    Table(int rows_, int cols_, std::vector<std::vector<bool>>& table_){
        rows = rows_;
        cols = cols_;
        table = table_;
    }
};

#endif