#include <iostream>
#include <vector>
#include <sstream>

using namespace std;

class Shape {
  public:
  	virtual ~Shape() {};
    virtual void Draw(vector<vector<char>>& matrix) const = 0;	

};

class Rectangle : public Shape {
   private:
       int m_x,m_y;
   	   unsigned int m_height;
	   unsigned int m_width;

   public:
   	   
	   Rectangle(int x,int y,unsigned int height,unsigned int width)
	   : m_x(x), m_y(y), m_height(height), m_width(width) {}
	   
	  void Draw(vector<vector<char>>& matrix) const override {
        for (int i = 0; i < (int)m_height; ++i) {
            for (int j = 0; j < (int)m_width; ++j) {
                int row = m_y + i;
                int col = m_x + j;
                if (row >= 0 && row < (int)matrix.size() &&
                    col >= 0 && col < (int)matrix[0].size()) 
                {
                    matrix[row][col] = '|';
                }
            }
        }
    }
      
};

class Circle : public Shape {
	private:
		unsigned int m_x;
		unsigned int m_y;
		unsigned int m_radius;
	public:
		Circle(unsigned int x,unsigned int y,unsigned int radius)
		: m_x(x), m_y(y), m_radius(radius) {}

	void Draw(vector<vector<char>>& matrix) const override {
   		 unsigned int rows = matrix.size();
    	 if (!rows) return;
   		 unsigned int cols = matrix[0].size();
   		 if (!cols) return;

   		 unsigned int centerX = m_x + m_radius;
    	 unsigned int centerY = m_y + m_radius;
   		 unsigned int r2 = m_radius * m_radius;

    	unsigned int endX = (centerX + m_radius < rows) ? centerX + m_radius : rows - 1;
    	unsigned int endY = (centerY + m_radius < cols) ? centerY + m_radius : cols - 1;

   		 for (unsigned int x = m_x; x <= endX; ++x) {
       		 for (unsigned int y = m_y; y <= endY; ++y) {
           		 unsigned int dx = (x > centerX) ? x - centerX : centerX - x;
            	 unsigned int dy = (y > centerY) ? y - centerY : centerY - y;
           		 if (dx * dx + dy * dy <= r2) matrix[x][y] = 'o';
        	}
    	}
	}

};


class Cross : public Shape {
private:
    unsigned int m_x;
    unsigned int m_y;
    unsigned int m_height;

public:
	Cross(unsigned int x,unsigned int y,unsigned int height)
	: m_x(x), m_y(y), m_height(height) {} 

	void Draw(vector<vector<char>>& matrix) const override {
		int width ;
		if(m_height % 2 == 0){
			width = m_height / 2 + 1;
		}
		else {
    		width = m_height / 2 + 2;
		}
   		for(int i = 0;i < m_height ;++i){
		
			for(int j = 0;j < m_height/2 + 2;++j){
   	 			if(j == m_height/3 || i == m_height/2 - 1) {
					matrix[m_x + i][m_y + j] = '+';
				}
			}
		}
	}
};

class Canvas {
private:
	unsigned int m_height;
	unsigned int m_width;
    vector<vector<char>> matrix;
	vector<Shape*> shapes;
public:	
	Canvas(unsigned int height,unsigned int width)
	: m_height(height), m_width(width)
	{
		matrix.assign(m_height, vector<char>(m_width, '.'));
	}

	void AddShape(Shape* shape) {
    	
   		shapes.push_back(shape);
		shape->Draw(matrix);
		
	}

    	
	void Show() const {
        for (const auto& row : matrix) {
            for (char c : row) {
                cout << c << ' ';
            }
            cout << '\n';
        }
    }
};


void callRectangle(const vector<string>& commands, Canvas* canvas) {
    
    		if(commands.size() < 6) {
    			cout<<"Insufficient arguments for Add Rectangle";
				return;
			}
				
			int x = stoi(commands[2]);
           	int y = stoi(commands[3]);
           	int height = stoi(commands[4]);
           	int width = stoi(commands[5]);
				
			Shape* rectangle = new Rectangle(x,y,height,width);
			canvas->AddShape(rectangle);
		
}
void callCircle(const vector<string>& commands, Canvas* canvas) {
    
    		if(commands.size() < 5) {
    			cout<<"Insufficient arguments for Add Circle";
				return;
			}

			int x = stoi(commands[2]);
			int y = stoi(commands[3]);
			int radius = stoi(commands[4]);

			Shape* circle = new Circle(x,y,radius);
			canvas->AddShape(circle);
}
void callCross(const vector<string>& commands, Canvas* canvas) {
    
    	if(commands.size() < 5) {
    		cout<<"Insufficient arguments for Add Cross";
			return;
		}

		int x = stoi(commands[2]);
		int y = stoi(commands[3]);
		int height = stoi(commands[4]);

		Shape* cross = new Cross(x,y,height);
		canvas->AddShape(cross);

}
void CommandExecuter(const vector<string>& commands, Canvas* canvas) {
   	 	
		if(commands[0] == "show") {
    		canvas->Show();
		}
		if(commands[0] == "add" || commands[0] == "Add" ) {
			if(commands.size() < 2 ) {
    
				cout<<"Insufficient arguments for Add";
				return;
			}

			
		if(commands[1] == "rectangle" || commands[1] == "Rectangle"){
			callRectangle(commands,canvas);
		}	
			else if(commands[1] == "circle" || commands[1] == "Circle") {
				callCircle(commands,canvas);
			}

			else if(commands[1] == "cross" || commands[1] == "Cross") {
				callCross(commands,canvas);
			}
		}


}

int main() {
	Canvas* canvas = new Canvas(20,20);
	
	

	string line;

	do {
		cout << " -> ";
		getline(cin, line);
		
		if(line == "") continue;

		if (line != "exit") {
			vector<string> commands;
			istringstream iss(line);
			string word;
			while (iss >> word) {
				commands.push_back(word);
			}

			CommandExecuter(commands,canvas);
		}

	} while (line != "exit");

}
