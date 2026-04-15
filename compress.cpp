#include<iostream>
#include<string>
#include<unordered_map>
#include<vector>
#include<queue>
#include<bitset>
#include<fstream>
using namespace std;
typedef long long ll;


//Node class for huffman tree
class Node{
    public:
    char ch;
    ll frequency;
    Node* left;
    Node* right;

    //Constructor for Node class
    Node(char ch, ll frequency){
        this->ch=ch;
        this->frequency=frequency;
        left=right=NULL;
    }
};

//Compare class for:
//To compare between frequency of characters
//To implement min heap through priority queue
class Compare{
    public:
    bool operator()(Node* a, Node*b){
        return a->frequency > b->frequency;
    }
};

//Counts frequency of each character
unordered_map<char,ll> getFreq(string s){
    unordered_map<char,ll> mp;
    for(ll i=0;i<s.length();i++){
        mp[s[i]]++;
    }
    return mp;
}

string inputString(){
    //Opens the text file
    ifstream inputFile("input.txt");

    string line;
    string s;

    //Reads line from file and store in string
    while(getline(inputFile, line)){
        s+=line + '\n';
    };

    //Closes the file
    inputFile.close();
    cout<<s.size()<<endl;
    return s;
}

//Builds Huffman tree and returns root node
Node* buildHuffmanTree(priority_queue<Node*, vector<Node*>, Compare> pq){
    while(pq.size()>=2){
        Node* leftNode = pq.top();
        pq.pop();

        Node* rightNode = pq.top();
        pq.pop();

        ll newFreq = leftNode->frequency + rightNode->frequency;

        Node* combinedNode = new Node('\0',newFreq);

        combinedNode->left = leftNode;
        combinedNode->right = rightNode;
        
        pq.push(combinedNode);
    }

    Node* root = pq.top();
    return root;
}

void buildHuffmanCodeMap(Node* root, string code, unordered_map<char,string> &charCodes){
    if(root == NULL){
        return;
    }

    if(root->left == NULL && root->right == NULL){
        charCodes[root->ch] = code;
    }

    buildHuffmanCodeMap(root->left, code + '0', charCodes);
    buildHuffmanCodeMap(root->right, code + '1', charCodes);

    return;
}

//Converts input string to compressed string
pair<string, int> writeCompressedString(string s, unordered_map<char,string> charCodes){
    //Write input to a string based on the result of Huffman tree
    string convertedText = "";
    for(char ch : s){
        convertedText += charCodes[ch];
    }
    
    //Add padding to make length multiple of 8
    int padding = 8 - convertedText.length()%8;
    if(padding>0){
        convertedText.append(padding, '0');
    }

    //Compress futher before writing compressed file
    //Convert group of eight chars (0s and 1s) of size 8 bytes to 1 byte:
    //1. Each char has size of 1 byte so group of eight char is of 8 bytes
    //2. Check ASCII value for 8 digit binary code
    //3. Write its corresponding character to reduce size to 1 byte

    string compressedString = "";
    for(ll i=0;i<convertedText.length();i+=8){
        bitset<8> bits(convertedText.substr(i,8));
        compressedString += static_cast<char>(bits.to_ulong());
    }

    return make_pair(compressedString, padding);
}

//Convert Huffman tree to string format to access it while decompression
string encodeTree(Node* root){
    if(root == NULL){
        return "";
    }

    if(root->left == NULL && root->right == NULL){
        return '1' + string(1, root->ch);
    }

    return '0' + encodeTree(root->left) + encodeTree(root->right);
}

void writeCompressedFile(string encodedtree, char divider, char paddingAdded, string compressedInput){
    //Writes file with binary data with name - compressedInputFile.bin
    ofstream compressedFile("compressedInputFile.bin", ios::binary);

    //Adds details
    compressedFile<<encodedtree<<divider;

    //Writes padding
    char padding = static_cast<char>(padding);
    compressedFile.write(&padding, 1);
    //Writes binary data of compressed text
    compressedFile.write(compressedInput.data(), compressedInput.size());

    compressedFile.close();
}

//Compresses data and calls to write compressed file function
void huffmanCompression(string s, unordered_map<char,ll> charfreq){
    ll n = s.length();

    priority_queue<Node*, vector<Node*>, Compare> pq;
    for(pair<char,ll> p : charfreq){
        Node* newNode = new Node(p.first, p.second);
        pq.push(newNode);
    }
    // while(!pq.empty()){
    //     cout<<pq.top()->ch<<" "<<pq.top()->frequency<<endl;
    //     pq.pop();
    // }

    Node* root = buildHuffmanTree(pq);

    string code = "";
    unordered_map<char,string> charCodes;
    buildHuffmanCodeMap(root, code, charCodes);
    // for(pair<char,string> pa: charCodes){
    //     cout<<pa.first<<" "<<pa.second<<endl;
    // }

    string encodedTree = encodeTree(root);
    char divider = '|';
    char paddingAdded = (char)writeCompressedString(s, charCodes).second;
    string compressedInput = writeCompressedString(s, charCodes).first;

    writeCompressedFile(encodedTree, divider, paddingAdded, compressedInput);
}

int main(){

    string s = inputString();
    //cout<<s<<endl;
    unordered_map<char,ll> charFreq = getFreq(s);
    huffmanCompression(s,charFreq);
    // for(pair<char,ll> ch:charFreq){
    //     cout<<ch.first<<" "<<ch.second<<endl;
    // }

return 0;

}