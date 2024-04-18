#include "Table.h"

std::string Table::get(int row, int col){
    return table[row][col];
}

int Table::getRowNum(){
    return rows;
}

int Table::getColNum(){
    return cols;
}
