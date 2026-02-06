#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>

char keys[1024][101];
char values[1024][101];
int key_count = 0;

char *ReadFile(const char *path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);

    int file_size = file.tellg();
    file.seekg(0);
    char *text = new char[file_size + 1];

    file.read(text, file_size);
    file.close();
    text[file_size] = '\0';

    return text;
}

int ParsingArguments(int argc, char *argv[], char *&template_path, char *&data_path, char *&output_path)
{
    for (int i = 1; i < argc; i++)
    {
        char *arg = argv[i];

        if (strcmp(arg, "-t") == 0)
        {
            if (template_path != nullptr)
            {
                return 2;
            }
            if (i + 1 < argc)
            {
                template_path = argv[i + 1];
                i++;
            }
            else
            {
                return 2;
            }
        }
        else if (strncmp(arg, "--template=", 11) == 0)
        {
            if (template_path != nullptr)
            {
                return 2;
            }
            template_path = arg + 11;
        }

        else if (strcmp(arg, "-d") == 0)
        {
            if (data_path != nullptr)
            {
                return 2;
            }
            if (i + 1 < argc)
            {
                data_path = argv[i + 1];
                i++;
            }
            else
            {
                return 2;
            }
        }
        else if (strncmp(arg, "--data=", 7) == 0)
        {
            if (data_path != nullptr)
            {
                return 2;
            }
            data_path = arg + 7;
        }

        else if (strcmp(arg, "-o") == 0)
        {
            if (output_path != nullptr)
            {
                return 2;
            }
            if (i + 1 < argc)
            {
                output_path = argv[i + 1];
                i++;
            }
            else
            {
                return 2;
            }
        }
        else if (strncmp(arg, "--output=", 9) == 0)
        {
            if (output_path != nullptr)
            {
                return 2;
            }
            output_path = arg + 9;
        }
        else
        {
            return 2;
        }
    }
    return 0;
}

bool CheckReadFile(char *&path)
{
    std::ifstream file(path);
    return file.is_open();
}

bool CheckWriteFile(char *&path)
{
    std::ofstream file(path);
    return file.is_open();
}

int CheckPath(char *&template_path, char *&data_path, char *&output_path)
{
    if (!CheckReadFile(template_path))
    {
        return 3;
    }
    if (!CheckReadFile(data_path))
    {
        return 3;
    }
    if (output_path != nullptr)
    {
        if (!CheckWriteFile(output_path))
        {
            return 3;
        }
    }
    return 0;
}

bool CheckComment(char* pointer)
{

    while (*pointer == ' ')
    {
        pointer++;
    }
    if (*pointer == '#')
    {
        return true;
    }
    if (*pointer == '/')
    {
        if (*(pointer + 1) == '/')
        {
            return true;
        }
    }
    return false;
}

bool CharIsValid(char c)
{
    return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_');
}

bool StringIsValid(char *str)
{
    while (*str != '\0')
    {
        if (!CharIsValid(*str))
            return false;
        str++;
    }
    return true;
}

void SkipSpaces (char*& pointer){
    while (*pointer == ' ' || *pointer == '\t'){
        pointer++;
    }
}

// void cout(char* pointer){
//     while(*pointer!='\0'){
//         std::cout<< *pointer;
//         pointer++;
//     }
// }

bool ReadWord(char *&pointer, char *buffer, char separator)
{
    int i = 0;
    SkipSpaces(pointer);

    while (*pointer != '\0' && *pointer != separator && *pointer != '\n') buffer[i++] = *pointer++;
    if (i == 0)
    {
        return false;
    }
    buffer[i] = '\0';
    for(int j = i - 1;j > 0;j--) {
        if (buffer[j] == ' '){
            buffer[j] = '\0';
        }
        else{
            break;
        }
    }
    if (!StringIsValid(buffer))
    {
        return false;
    }
    return true;
}

int ParseDataText(char* data_text) { 
    char* curr_pos = data_text;

    while(*curr_pos != '\0') {

        SkipSpaces(curr_pos);

        if (*curr_pos == '\0') break;

        if(CheckComment(curr_pos) || *curr_pos == '\n' ) {
            while (*curr_pos != '\0' && *curr_pos != '\n') {
                curr_pos++;

            }
            if (*curr_pos == '\n') curr_pos++;
            continue;
        }

        if (!ReadWord(curr_pos, (&keys[key_count][0]), '=' )) { // problem here 
            return 5;
        }

        if (*curr_pos == '=') curr_pos++;
        else return 5;

        if (!ReadWord(curr_pos, (&values[key_count][0]), '\n')) {
            return 5;
        }

        bool copy = false;

        for(int i = 0; i < key_count; i++) {
            if(strcmp(keys[i], keys[key_count]) == 0) {
                strcpy(values[i], values[key_count]);
                copy = true;
                break;
            }
        }

        if (!copy) key_count++;

        if (*curr_pos == '\n') curr_pos++;

    }
    return 0;
}

char* FindValue(char* key) {
    for (int i = 0; i < key_count; i++) {
        if (strcmp(keys[i], key) == 0) {
            return values[i];
        }
    }
    return nullptr;
}

int TemplateProcess(char* template_text, std::ostream& output) {
    char* pos = template_text;

    while (*pos != '\0') {
        if (*pos == '{' && *(pos+1) == '{') {
            pos += 2;
            SkipSpaces(pos);
            int i = 0;
            char var_name[101];

            while (*pos != '\0' && *pos != '}' && *pos != ' ' && *pos != '\n') {
                if (!CharIsValid(*pos)) {
                    return 4;
                }
                var_name[i++]=*pos++;
            }
            if (i == 0) {
                return 4;
            }

            var_name[i] = '\0';
            SkipSpaces(pos);

            if (*pos != '}' || *(pos+1)!= '}') {
                return 4;
            }
            pos += 2;
            
            char* value = FindValue(var_name);
            if (value == nullptr) {
                return 1;
            }
            output << value;

        } else {
            output << *pos;
            pos++;
        }
    }
    return 0;
}

int main(int argc, char *argv[])
{

    char *template_path = nullptr;
    char *data_path = nullptr;
    char *output_path = nullptr;

    int parse_result = ParsingArguments(argc, argv, template_path, data_path, output_path);
    if (parse_result != 0)
    {
        return parse_result;
    }

    int check_result = CheckPath(template_path, data_path, output_path);
    if (check_result != 0)
    {
        return check_result;
    }

    char *template_text = ReadFile(template_path);
    char *data_text = ReadFile(data_path);

    if (!template_text || !data_text) {
        delete[] template_text;
        delete[] data_text;
        return 3;
    } 

    int data_result = ParseDataText(data_text);
    if(data_result != 0) {
        delete[] template_text;
        delete[] data_text;
        return data_result;
    }

    std::ofstream output_file;
    std::ostream *output_stream = &std::cout;
    bool have_output = false;
    if (output_path != nullptr) {
        output_file.open(output_path);
        if (!output_file.is_open()){
            delete[] template_text;
            delete[] data_text;
            return 3;
        }
        output_stream = &output_file;
        have_output = true;
    }

    int template_result = TemplateProcess(template_text, *output_stream);

    if (output_path != nullptr) {
        output_file.close();

        if (template_result != 0 && have_output) {
            std::remove(output_path);
        }

    }

    delete[] template_text;
    delete[] data_text;
    return template_result;
}