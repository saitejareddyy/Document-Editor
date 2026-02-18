#include<bits/stdc++.h>
#include<fstream>
using namespace std;

class DocumentElement {
public: 
    virtual string render() = 0;
};

class TextElement : public DocumentElement {
private:
    string text;
public:
    TextElement(string text){
        this->text = text;
    }

    string render() override {
        return text + "\n";
    }
};

class ImageElement : public DocumentElement {
private:
    string imagePath;
public:
    ImageElement(string imagePath){
        this->imagePath = imagePath;
    }

    string render() override {
        return "[Image: " + imagePath + "]\n";
    }
};

class NewLineElement : public DocumentElement {
public:
    string render() override {
        return "\n";
    }
};

class TabeSpaceElement : public DocumentElement {
public:    
    string render() override {
        return "\t";
    }
}; 

class Document {
private:
    vector<DocumentElement*> documentElements; 
public:

    void addElement(DocumentElement* element){
        documentElements.push_back(element);
    }

    string render(){
        string result;
        for(auto element: documentElements){
            result += element->render();
        }
        return result;
    }
};

//Persistance Interface

class Persistence {
public:
    virtual void save(string data) = 0;
};

class FileStorage: public Persistence {
public:
    void save(string data) override {
        ofstream outFile("document.txt");
        if(outFile){
            outFile << data; 
            outFile.close();
            cout<< "Document saved to document.txt" << endl;
        }
        else{
            cerr << "Error saving document to file." << endl;
        }
    }
};

class DBStorage : public Persistence {
public:
    void save(string data) override {
        // Save to DB logic here
    }
};

class DocumentEditor {
private:
    Document* document;
    Persistence* storage;
    string renderedDocument;

public:
    DocumentEditor(Document* document, Persistence* storage) {
        this->document = document;
        this->storage = storage;
    }

    void addText(string text){
        document -> addElement(new TextElement(text));
    }
    void addImage(string path){
        document -> addElement(new ImageElement(path));
    } 

    void addNewLine(){
        document -> addElement(new NewLineElement());
    }

    void addTabSpace(){
        document -> addElement(new TabeSpaceElement());
    }

    string renderDocument(){
        if(renderedDocument.empty()){
            renderedDocument = document -> render();
        }
        return renderedDocument;
    }

    void saveDocument(){
        storage -> save(renderDocument());
    }
};

int main(){
    Document* document = new Document();
    Persistence* storage = new FileStorage();

    DocumentEditor* editor = new DocumentEditor(document, storage);

    editor -> addText("Hello, World!");
    editor->addText("This is a Documnent Editor. Using SOLID Principles.");
    editor->addText("Desgined by: Saiteja Reddy Damma");
    editor->addNewLine();
    editor->addImage("path/to/image.jpg");


    //Render and display the final document
    cout << editor->renderDocument() << endl;
    
    editor->saveDocument();

    return 0;
}