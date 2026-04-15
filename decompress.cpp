#include<iostream>
#include<fstream>
#include<bitset>
#include<string>
using namespace std;
typedef long long ll;

//Node class for Huffman tree
class Node{
    public:
    char ch;
    Node* left;
    Node* right;

    //Constructors
    Node(char ch){
        this->ch = ch;
        left = right = NULL;
    }

    Node(){
        ch = '\0';
        left = right = NULL;
    }
};

ll idx = 0;
//Decodes and builds tree from tree string
Node* decodeTree(string TreeStr){
    if(idx >= TreeStr.length()){
        return NULL;
    }

    if(TreeStr[idx] == '1'){
        idx++;
        Node* newNode = new Node(TreeStr[idx]);
        idx++;
        return newNode;
    }

    if(TreeStr[idx] == '0'){
        idx++;
        Node* newNode = new Node();
        newNode->left = decodeTree(TreeStr);
        newNode->right = decodeTree(TreeStr);
        return newNode;
    }
}

//Returns original data
string returnOriginalData(string &textData, Node* root){
    string decompressedData = "";
    Node* curr = root;
    for(char c : textData){
        if(c == '0'){
            curr = curr->left;
        }
        else{
            curr = curr->right;
        }

        if(curr->left == NULL && curr->right == NULL){
            decompressedData += curr->ch;
            curr = root;
        }
    }
    
    return decompressedData;
}

//Writes output (decompressed data) file
void writeOutputFile(string originalData){
    ofstream output("output.txt");
    output << originalData;
    output.close();

    cout<<"Decompression Successful! Decompressed data is saved in output.txt file"<<endl;
}

//Performs decompression of compressed file
void huffmanDecompression(ll dividerIdx, string TreeStr, int padding, string data){
    //Returns root of decoded tree
    idx = 0;
    Node* root = decodeTree(TreeStr);

    string textData = "";

    for(char ch : data){
        textData += bitset<8>((unsigned char)ch).to_string();
    }
    
    //Removes padding added while compressing
    textData = textData.substr(0, textData.length() - padding);

    string originalData = returnOriginalData(textData, root);
    
    writeOutputFile(originalData);
}

int main(){

    //Reads the entire file and stores content in string
    ifstream binFile("compressedInputFile.bin", ios::binary);
    string binFileContent((istreambuf_iterator<char>(binFile)),{});
    binFile.close();

    //Extracts data stored in binary file
    //Divider
    ll dividerIdx = binFileContent.find('|');
    //Tree
    string TreeStr = binFileContent.substr(0,dividerIdx);
    //Padding
    int padding = static_cast<unsigned char>(binFileContent[dividerIdx+1]);
    //Compressed data
    string data = binFileContent.substr(dividerIdx+2);

    huffmanDecompression(dividerIdx, TreeStr, padding, data);

return 0;

}