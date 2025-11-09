#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
    string input;
    int choise;
    int count = 0;
    const int size = 10;
    int arr[size]{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 0 };

    do
    {
        cout << "\nEnter choice:\n"
            << "1 - Write text to file\n"
            << "2 - Save and read binary array\n"
            << "3 - Copy image file\n"
            << "0 - Exit\n> ";
        cin >> choise;

        switch (choise)
        {
        case 1:
        {
            ofstream file_txt("Text.txt", ios::app);
            cout << "Enter text (empty line to stop):\n";
            count = 0;
            cin.ignore();
            char buff[1000];

            while (true) {
                cin.getline(buff, 1000);
                string str = buff;
                if (str.empty()) {
                    count++;
                    if (count == 1)
                        break;
                }
                else {
                    count = 0;
                    file_txt << str << "\n";
                }
            }
            file_txt.close();
            break;
        }

        case 2:
        {
            ofstream out("Array.txt", ios::binary | ios::out | ios::trunc);
            out.write((char*)&size, sizeof(size));
            out.write((char*)arr, sizeof(arr));
            out.close();

            ifstream in("Array.txt", ios::binary | ios::in);
            in.read((char*)&count, sizeof(count));
            int* arr2 = new int[count];
            in.read((char*)arr2, sizeof(int) * count);
            in.close();

            cout << "Array read from file: ";
            for (int i = 0; i < count; i++)
                cout << arr2[i] << " ";
            cout << endl;

            delete[] arr2;
            break;
        }

        case 3:
        {
            const string sourceFile = "img.jpg";      
            const string copyFile = "img_copy.jpg";   

            ifstream src(sourceFile, ios::binary);
            ofstream dst(copyFile, ios::binary);

            if (!src.is_open() || !dst.is_open())
                return 1; 

            const size_t bufferSize = 4096;
            char buffer[bufferSize];

            while (src.read(buffer, bufferSize))
                dst.write(buffer, src.gcount());
            dst.write(buffer, src.gcount());

            src.close();
            dst.close();

            cout << "Image copied successfully!\n";
            break;
        }

        case 0:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Unknown choice\n";
            break;
        }

    } while (choise != 0);

    return 0;
}
