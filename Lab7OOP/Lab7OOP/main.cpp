#include "Tree.h"
#include <iostream>

float operator"" _Kelvin(unsigned long long int x)
{
	return x - 273.15;
}

float operator"" _Fahrenheit(unsigned long long int x)
{
	return (x - 32) / 1.8;
}

bool isMatch(int val, int target) {
    return val == target;
}

bool desc(int a, int b) {
    return a > b;
}

int main()
{
	float a = 300_Kelvin;
	float b = 120_Fahrenheit;
	printf("%f %f\n", a, b);

    Tree<int> myTree;

    auto root = myTree.add_node(nullptr, 100);
    printf("Root added: %d\n", myTree.get_value(root));

    myTree.add_node(root, 50);
    myTree.add_node(root, 200);
    myTree.add_node(root, 10);

    printf("Nodes in tree: %d\n", myTree.count(root));

    printf("Children before sort: ");
    for (int i = 0; i < root->ccount; i++) printf("%d ", root->child[i]->value);

    myTree.sort(root); 

    printf("\nChildren after sort:  ");
    for (int i = 0; i < root->ccount; i++) printf("%d ", root->child[i]->value);

    int seek = 200;
    auto found = myTree.find(nullptr, isMatch, seek);
    if (found) {
        printf("\nSuccessfully found node: %d", found->value);
    }
    else {
        printf("\nValue %d not found.", seek);
    }

    printf("\n\nTesting complete.\n");

	return 0;
}