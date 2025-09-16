#include<string>
class buffer{
    private:
        std::string s;
    public:
        std::string read(){
            return s;
        }      
        void write(std::string line){
            s.append(line);
        }
        void clear(){
            s.clear();
        }
        std::string get(){
            return s;
        }

};