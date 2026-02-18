#include<bits/stdc++.h>
#include<fstream>
using namespace std;

class DocumentEditor {
private:
    vector<string> documentElements;
    string renderedDocument;

public:
    void addText(string text){
        documentElements.push_back(text);
    }
    
    void addImage(string path){
        documentElements.push_back(path);
    }

    string renderDocument(){
        if(renderedDocument.empty()){
            string result;
            for(auto element: documentElements){
                if(element.find(".jpg") != string::npos || element.find(".png") != string::npos){
                    result += "[image "  + element + "]" + "\n";
                } else {
                    result += element  + "\n";
                }
            }
            renderedDocument = result;
        }
        return renderedDocument;
    }

    void saveToFile(){
        ofstream file("document.txt");
        if(file.is_open()){
            file<< renderDocument();
            file.close();
            cout<< "Document saved to document.txt" << endl;
        }
        else {
            cout<< "Unable to open file for writing." << endl;
        }
    }

};

int main(){
    DocumentEditor editor;
    editor.addText("Hello, this is a document editor.");
    editor.addImage("picture.jpg");
    editor.addText("Hi I am Saiteja Reddy Damma");
    cout<<editor.renderDocument()<<endl;
    editor.saveToFile();
    return 0;
}