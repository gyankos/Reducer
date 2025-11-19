//
// Created by giaco on 18/11/2025.
//

#include <cstring>
#include <string>
#include <fstream>
#include <iostream>

#include "ltlf2fol/ltlf2fol.h"
#include "ltlf2fol/ltl_formula.h"
#include "ltlf2fol/trans.h"
#include "ltlf2fol/utility.h"
using namespace std;

#define MAXN 1000000
char in[MAXN];

int main (int argc, char ** argv)
{

    string StrLine;
    std::string input;
    std::string format;
    if(argc != 3){
        cout<<"Usage: ./ltlf2fol format(NNF, BNF) filename"<<endl;
        return 0;
    }
    input = argv[2];
    format = argv[1];
    ifstream myfile(input);
    if (!myfile.is_open()) //判断文件是否存在及可读
    {
        printf("unreadable file!");
        return -1;
    }
    getline(myfile, StrLine);
    myfile.close(); //关闭文件
    strcpy (in, StrLine.c_str());
    printf ("#%s\n", in);

    ltl_formula *root = getAST (in);
    ltl_formula *bnfroot = bnf (root);
    ltl_formula *newroot;
    printf ("#%s\n", to_string (bnfroot).c_str ());
    if(format == "NNF"){
        printf ("#NNF format\n");
        newroot = nnf (bnfroot) ;
    }
    else{
        printf ("#BNF format\n");
        newroot = bnfroot;
    }

    printf ("#%s\n", to_string (newroot).c_str ());
    ltlf2fol (newroot);



    // printf ("%s\n", res.c_str ());
    destroy_formula (root);
    destroy_formula (newroot);
    //destroy_formula (nnfroot);
}






