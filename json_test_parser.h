#ifndef JSON_TEST_PARSER_H
#define JSON_TEST_PARSER_H

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <fstream>
#include <sstream>

class JSONValue {
public:
    enum Type { NULL_TYPE, BOOL, NUMBER, STRING, ARRAY, OBJECT };
    
private:
    Type type;
    bool bool_value;
    double number_value;
    std::string string_value;
    std::vector<JSONValue> array_value;
    std::map<std::string, JSONValue> object_value;

public:
    JSONValue() : type(NULL_TYPE) {}
    JSONValue(bool value) : type(BOOL), bool_value(value) {}
    JSONValue(double value) : type(NUMBER), number_value(value) {}
    JSONValue(int value) : type(NUMBER), number_value(value) {}
    JSONValue(const std::string& value) : type(STRING), string_value(value) {}
    JSONValue(const char* value) : type(STRING), string_value(value) {}
    JSONValue(const std::vector<JSONValue>& value) : type(ARRAY), array_value(value) {}
    JSONValue(const std::map<std::string, JSONValue>& value) : type(OBJECT), object_value(value) {}

    Type GetType() const { return type; }
    bool AsBool() const { return bool_value; }
    double AsNumber() const { return number_value; }
    int AsInt() const { return static_cast<int>(number_value); }
    const std::string& AsString() const { return string_value; }
    const std::vector<JSONValue>& AsArray() const { return array_value; }
    const std::map<std::string, JSONValue>& AsObject() const { return object_value; }

    bool HasKey(const std::string& key) const {
        return type == OBJECT && object_value.find(key) != object_value.end();
    }

    const JSONValue& operator[](const std::string& key) const {
        static JSONValue null_value;
        if (type == OBJECT) {
            auto it = object_value.find(key);
            if (it != object_value.end()) return it->second;
        }
        return null_value;
    }

    const JSONValue& operator[](size_t index) const {
        static JSONValue null_value;
        if (type == ARRAY && index < array_value.size()) {
            return array_value[index];
        }
        return null_value;
    }

    size_t Size() const {
        if (type == ARRAY) return array_value.size();
        if (type == OBJECT) return object_value.size();
        return 0;
    }
};

class JSONParser {
private:
    std::string json_text;
    size_t position;

    void SkipWhitespace() {
        while (position < json_text.size() && isspace(json_text[position])) {
            position++;
        }
    }

    char Peek() {
        SkipWhitespace();
        if (position >= json_text.size()) return '\0';
        return json_text[position];
    }

    char Next() {
        SkipWhitespace();
        if (position >= json_text.size()) return '\0';
        return json_text[position++];
    }

    JSONValue ParseValue();
    JSONValue ParseObject();
    JSONValue ParseArray();
    JSONValue ParseString();
    JSONValue ParseNumber();
    JSONValue ParseBoolean();
    JSONValue ParseNull();

public:
    JSONValue Parse(const std::string& json_str) {
        json_text = json_str;
        position = 0;
        return ParseValue();
    }
};

JSONValue JSONParser::ParseValue() {
    char ch = Peek();
    if (ch == '{') return ParseObject();
    if (ch == '[') return ParseArray();
    if (ch == '"') return ParseString();
    if (ch == 't' || ch == 'f') return ParseBoolean();
    if (ch == 'n') return ParseNull();
    if (isdigit(ch) || ch == '-') return ParseNumber();
    return JSONValue();
}

JSONValue JSONParser::ParseObject() {
    std::map<std::string, JSONValue> obj;
    Next();
    
    while (Peek() != '}' && position < json_text.size()) {
        std::string key = ParseString().AsString();
        
        if (Next() != ':') break; 
        
        JSONValue value = ParseValue();
        obj[key] = value;
        
        if (Peek() == ',') Next();
    }
    
    Next(); 
    return JSONValue(obj);
}

JSONValue JSONParser::ParseArray() {
    std::vector<JSONValue> arr;
    Next(); 
    
    while (Peek() != ']' && position < json_text.size()) {
        arr.push_back(ParseValue());
        
        if (Peek() == ',') Next();
    }
    
    Next(); 
    return JSONValue(arr);
}

JSONValue JSONParser::ParseString() {
    std::string str;
    Next(); 
    
    while (position < json_text.size() && json_text[position] != '"') {
        str += json_text[position++];
    }
    
    Next(); 
    return JSONValue(str);
}

JSONValue JSONParser::ParseNumber() {
    std::string num_str;
    char ch = Peek();
    
    while (position < json_text.size() && 
           (isdigit(ch) || ch == '-' || ch == '.' || ch == 'e' || ch == 'E')) {
        num_str += json_text[position++];
        ch = Peek();
    }
    
    return JSONValue(std::stod(num_str));
}

JSONValue JSONParser::ParseBoolean() {
    if (json_text.substr(position, 4) == "true") {
        position += 4;
        return JSONValue(true);
    } else if (json_text.substr(position, 5) == "false") {
        position += 5;
        return JSONValue(false);
    }
    return JSONValue();
}

JSONValue JSONParser::ParseNull() {
    if (json_text.substr(position, 4) == "null") {
        position += 4;
    }
    return JSONValue();
}

class TestConfig {
private:
    JSONValue config_data;

public:
    bool LoadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Cannot open config file: " << filename << std::endl;
            return false;
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string json_content = buffer.str();

        JSONParser parser;
        config_data = parser.Parse(json_content);
        
        return config_data.GetType() == JSONValue::OBJECT;
    }

    const JSONValue& GetTestCases() const {
        return config_data["test_cases"];
    }
};

#endif