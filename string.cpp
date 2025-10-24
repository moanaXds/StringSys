#include<iostream>
using namespace std;

class String {
private:
    char *data;
    int length;

public:
    // Default constructor - Initialize an empty string.
    String()
    {
        data=new char[1];
        data[0]='\0';
        length=0;
    }

    // Constructor that initializes a string of a given size with null characters.
    String(int size)
    {
        length=size;
        data=new char[length+1];
        for(int i=0;i<length ;i++)
        {
            data[i]='\0';
        }
    }

    // Constructor that initializes the string with a character array str.
    String(const char* str)
    {
        length=0;

        if(str==nullptr)
        {
            data=new char[1];
            data[0]='\0';
        }
        else
        {
            while(str[length]!='\0') length++;
            
            data=new char[length+1];
            for(int i=0;i<length;i++)
            {
                data[i]=str[i];
            }
            data[length]='\0';
        }

    }

    // Copy constructor - Create a new string as a copy of another String object.
    String(const String &str)
    {
        length=str.length;

        data=new char[length+1];

    // Constructor
        for(int i=0;i<length;i++)
        {
            data[i]=str.data[i];
        }
        
        data[length]='\0';
    }

    // Destructor - Deallocate any allocated memory for the data.
    ~String()
    {
        delete[] data;
    }

    // Return the current length of the string.
    int strLength() const
    {
        return length;
    }

    // Clear the contents of the string, setting length to 0.
    void clear()
    {
        delete[] data;
        length=0;
        data=new char[1];
        data[0]='\0';
    }

    // Check if the string is empty.
    bool empty() const
    {
        return length==0;
    }

    // Find the first index of character c in the string.
    int charAt(char c) const
    {
        for(int i=0;i<length;i++)
        {
            if(data[i]==c)
            {
                return i;
            }
        }
        return -1;
    }

    // Getter for the actual character array data.
    const char* getData() const
    {
        return data;
    }

    // Compare the current string with a given character array str.
    bool equals(const char* str) const
    {
        if(str==nullptr)return length==0;

        for(int i=0;i<length;i++)
        {

            if(data[i]!=str[i])
            {
                return false;
            }
        }
        return str[length]=='\0';
    }

    // Compare the string with a character array str without considering case.
    bool equalsIgnoreCase(const char* str) const
    {
        if(str==nullptr)return length==0;

        for(int i=0; i<length;i++)
        {
            char c1=data[i];
            char c2=str[i];
            
            if(c1!=c2)
            {
                if(c1>='a' && c1<='z')
                {
                    if(c2!=c1-32)
                    {
                        return false;
                    }    
                }
                else if(c1>='Z' && c1<='Z')
                {
                    if(c2!=c1+32)
                    {
                        return false;
                    }
                }
                else
                {
                    return false;
                }
            }
        }
        return str[length]=='\0';
    }

    // Search for a substring starting at startIndex; return from found position till end.
    char* substring(const char* substr, int startIndex) const
    {
        if(substr==nullptr || startIndex<0 ) return nullptr;
        int len=0;
        while(substr[len]!='\0')len++;

        if(len==0 || startIndex+len > length)return nullptr;

        int i,j;
        for(i=startIndex;i<length-len;i++)
        {
            for(j=0;j<len;j++)
            {
                if(data[i+j]!=substr[j])
                {
                    break;
                }
            }
            if(j==len)return &data[i];
        }
        return nullptr;
    }

    // Search for a substring between startIndex and endIndex.
    char* substring(const char* substr, int startIndex, int endIndex) const
    {
        if(substr==nullptr || startIndex<0 || startIndex>endIndex || endIndex>=length ) return nullptr;
        int len=0;
        while(substr[len]!='\0')len++;

        if(len==0 || len<endIndex-startIndex+1)return nullptr;
        int i,j;
        for(i=startIndex;i<endIndex-startIndex+1;i++)
        {
            for(j=0;j<len;j++)
            {
                if(data[i+j]!=substr[j])
                {
                    break;
                }
            }
            if(j==len)return &data[i];
        }
        return nullptr;
    }

    // Output the contents of the character array.
    void print() const
    {
        for(int i=0;i<length;i++)
        {
            cout<<data[i]<<" ";
        }
        cout<<endl;
    }

    // Replace all occurrences of findStr with replaceStr in the string.
    void findReplace(const char* findStr, const char* replaceStr)
    {
        if(!findStr || !replaceStr)return;

        int lenfind=0;
        int lenrep=0;

        while(findStr[lenfind]!='\0')lenfind++;
        while(replaceStr[lenfind]!='\0')lenfind++;

        int match=0;
        int j;
        for(int i=0;i<length-lenfind;i++)
        {
            bool ismatch=true;
            for(int j=0;j<lenfind ;j++)
            {
                if(data[i+j]!=findStr[j])
                {
                    ismatch=false;
                    break;
                }
            }
            if(ismatch)
            {
                match++;
                i=i+lenfind-1; // skip through the already find part
            }

            if(match==0)return;

            int lenn=length + match *(lenrep-lenfind);

            char* data2=new char[lenn+1];

            int oldp=0;
            int newp=0;

            while(oldp<length)
            {
                bool same=true;
                for(int i=0;i<lenfind;i++)
                {
                    if(oldp+i >=length || data[oldp+i]!=findStr[i])
                    {
                        match =false;
                        break;
                    }
                }
                if(match)
                {
                    for(int i=0;i<lenfind;i++)
                    {
                        data2[newp++]=replaceStr[i];
                    }
                    oldp=oldp+lenfind;
                }
                else
                { 
                    data2[newp++]=data[oldp++];
                }
            }
            data2[lenn]='\0';

            delete[] data;
            data=data2;
            length=lenn;

        }
    }

    // Append the given character array str to the end of the current string.
    void append(const char* str)
    {
        if(str==nullptr)return;

        int len=0;
        
        while(str[len]!='\0')len++;

        int lenn= length + len;
        char* data2=new char[lenn+1];

        for(int i=0;i<length;i++)
        {
            data2[i]=data[i];
        }  
        for(int i=0; i<lenn;i++)
        {
            data2[length+i]=str[i];
        }  
        data2[lenn]='\0';
        delete[] data;

        data=data2;
        length=lenn;
    }

    // Insert the given character array str at the specified index.
    void insert(int index, const char* str)
    {
        if(str==nullptr || index<0 || index>length)return;
        int len=0;
        while(str[len]!='\0')len++;

        int lenn=length+len;
        char* data2=new char[lenn+1];

        for(int i=0;i<index;i++)
        {
            data2[i]=data[i];
        }
        for(int i=0;i<len;i++)
        {
            data2[i+index]=data[i];
        }
        for(int i=index; i<length;i++)
        {
            data2[i+len]=data[i];
        }
        data2[lenn]='\0';

        delete data;
        lenn=length;
        data2=data;
    }

    // Remove all occurrences of a given character from the string.
    void removeChar(char c)
    {
        int lenn=0;
        int index=0;
        for(int i=0;i<length;i++)
        {
            if(data[i]!=c)lenn++;
        }

        char* data2=new char[lenn+1];
        for(int i=0;i<length;i++)
        {
            if(data[i]!=c)
            {
                data2[index++]=data[i];
            }
        }
        data2[lenn]='\0';

        delete[] data;
        data=data2;
        length=lenn;
   
    }

    // Convert all characters in the string to uppercase.
    void toUpperCase()
    {
        for(int i=0;i<length ;i++)
        {
            if(data[i]>='a' && data[i]<='z')
            {
                data[i]=data[i]-32;
            }
        }
    }

    // Convert all characters in the string to lowercase.
    void toLowerCase()
    {
        for(int i=0;i<length ;i++)
        {
            if(data[i]>='A' && data[i]<='Z')
            {
                data[i]=data[i]+32;
            }
        }

    }

    // Reverse the string in place.
    void reverse()
    {
        for(int i=0;i<length/2 ;i++)
        {
            int temp=data[i];
            data[i]=data[length-i-1];
            data[length-i-1]=temp;
        }
    }

    // Count the number of vowels in the string ('a', 'e', 'i', 'o', 'u').
    int countVowels() const
    {
        int count=length-length;
        for(int i=0;i<length ;i++)
        {
            if(data[i]=='a' ||data[i]=='e' ||data[i]=='i' ||data[i]=='o' ||data[i]=='u' ||data[i]=='A'|| data[i]=='E' ||data[i]=='I' ||data[i]=='O' ||data[i]=='U')
            {
                count++;
            }
        }  
        return count; 
    }

    // Split the string into an array of strings separated by the delimiter.
    // Return the number of splits.
    int split(char delimiter, String*& resultArray) const
    {
        int count=1;
        for(int i=0;i<length;i++)
        {
            if(data[i]==delimiter)count++;
        }

        resultArray=new String[count];

        int start=0;
        int index=0;

        for(int i=0;i<=length;i++)
        {
            if(i==length || data[i]==delimiter)
            {
                int sublen=i-start;
                char* substr=new char[sublen+1];

                for(int j=0;j<sublen;j++)
                {
                    substr[j]=data[start+j];
                }
                substr[sublen]='\0';

                resultArray[index]=String(substr);
                index++;
                delete[] substr;
                start=i+1;
            }
        }
        return count;

    }

    // Concatenate two String objects and return a new String object.
    String concatenate(const String& other) const
    {
        // add data[i] and other.data[i]
        int lenn=length+ other.length;
        char* data2= new char[lenn+1];

        for(int i=0;i<length;i++)
        {
            data2[i]=data[i];
        }

        for(int i=0;i<lenn;i++)
        {
            data2[length+i]=other.data[i];
        }
        data2[lenn]='\0';

        String s1(data2);
        return s1;

    }

    // Check if the string is a palindrome.
    bool isPalindrome() const
    {
        int end=length-1;
        for(int i=0;i<length/2;i++)
        {
            if(data[i]!=data[end])return false;
            end-=1;
        }
        return true;
    }

    // Find and return the first non-repeating character in the string.
    // Return '\0' if all characters are repeating.
    char firstNonRepeatingChar() const
    {
        for(int i=0;i<length;i++)
        {
            bool repeat=false;
            for(int j=0;j<length;j++)
            {
                if(i!=j && data[i]==data[j])
                {
                    repeat= true;
                    break;
                }

            }
            if(!repeat)
            {
                return data[i];
            }
        }
        return '\0';
    }

    // Return the longest repeated substring in the string.
    // If no repeated substring exists, return an empty string.
    String longestRepeatedSubstring() const
    {
        int maxStart = 0;       
        int maxLen = 0;
        for (int i = 0; i < length; i++) 
        {
            for (int len = 1; len <= length - i; len++)
            {
                // Extract substring from i with length len
                bool repeats = false;
                for (int j = i + 1; j <= length - len; j++)
                {
                    // Compare with substring starting at j
                    bool match = true;
                    for (int k = 0; k < len; k++)
                    {
                        if (data[i + k] != data[j + k])
                        {
                            match = false;
                            break;
                        }
                    }
                    if (match) 
                    {
                        repeats = true;
                        break;
                    }
                }
                // Update if this substring repeats and is longer
                if (repeats && len > maxLen) {
                    maxLen = len;
                    maxStart = i;
                }
            }
        }

        // If no repeated substring found, return empty string
        if (maxLen == 0) {
            return String("");
        }

        // Create substring from maxStart with maxLen
        char* subStr = new char[maxLen + 1];
        for (int i = 0; i < maxLen; i++) {
            subStr[i] = data[maxStart + i];
        }
        subStr[maxLen] = '\0';

        String result(subStr);
        delete[] subStr;
        return result;
    }
};

int main() {
   
    String s1;                   
    String s2(3);                
    String s3("fixer");         
    String s4(s3);             

    cout <<endl<<"------------"<<endl;

    
    cout<< s3.strLength() << "\n";
    cout<<"empty? "<< (s1.empty()?"Yes":"No")<<"\n";
    cout<< "Get Value : " << s3.getData() << "\n";
    

    cout <<endl<<"------------"<<endl;

    String s5("test");
    s5.print();
    
    cout <<endl<<"------------"<<endl;

    s5.append("ing");
    cout << "After append : ";
    s5.print();

    cout<<endl<<"------------"<<endl;
    
    s5.findReplace("test", "bes");
    cout<<"After replace: "; 
    s5.print();

    cout <<endl<<"------------"<<endl;
    
    s5.toUpperCase();
    cout<<"uppercase: "; 
    s5.print();

    cout <<endl<<"------------"<<endl;
    
    s5.toLowerCase();
    cout<<"lowercase: "; 
    s5.print();

    cout <<endl<<"------------"<<endl;

    s5.reverse();
    cout <<"After reverse : "; 
    s5.print();

    cout <<endl<<"------------"<<endl;
    

    String s6("hello");
    cout << "Vowels "<<s6.countVowels();

    cout <<endl<<"------------"<<endl;

    cout << "non-repeating 1st:" << s6.firstNonRepeatingChar() << "\n";


    cout <<endl<<"------------"<<endl;

    String s8("a,b,c");
    String* result=nullptr;
    int count = s8.split(',', result);
    cout << "Split : ";
    for(int i = 0; i < count; i++) {
        cout<< i << ": ";
        result[i].print();
    }

    cout <<endl<<"------------"<<endl;

    String st1("Hello ");
    String st2("World");

    // Test the concatenate method
    String res = st1.concatenate(st2);
    cout << "Concatenated: ";
    res.print();

    cout <<endl<<"------------"<<endl;

    String s9("Hello World");
    cout << "Original: "; 
    s9.print();

    cout <<endl<<"------------"<<endl;

    s9.removeChar('l');
    cout << "After removing 'l': "; 
    s9.print();
    
    cout <<endl<<"------------"<<endl;

    String s10("radar");
    cout<<"palindrome? : "<<(s10.isPalindrome()?"Yes" : "No");

    cout <<endl<<"------------"<<endl;

    String s11("banana");
    String longest = s11.longestRepeatedSubstring();
    cout << "Longest repeated : ";
    longest.print();

}
