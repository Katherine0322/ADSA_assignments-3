#include <iostream>
#include <string>
using namespace std;

int main(){
    //----------------------------------------------------------
    //1) Build the hash table: we use two parallel arrays to represent 26 slots.
    //table[i]: the word currently stored in slot i (empty string "" if none)
    //status[i]:the state of slot i, which can be "never" / "occupied" / "tombstone"
    //----------------------------------------------------------

    string table[26];
    string status[26];

    //2)Initialization: at the beginning, all 26 slots are "never used"
    for(int i=0;i<26;i++){
        table[i]="";//no word stored 
        status[i]="never";//status set to "never used"
    }

    //3)Read an entire line of input(the problem guanrantees only one line)
        //  For example: Aaaa Accc Abbb Daaa
        string line;
        if(!getline(cin,line)){
            //If no input is provided, output an empty line and exit
            cout<<"\n";
            return 0;
        }
    //4)Split the line into tokens by spaces
    //For example: if line="Aaaa Accc Abbb"
    //we should extract "Aaaa", "Accc", "Abbb" in sequence
    int pos=0;//current position in the string
    while(pos<(int)line.size()){
        //Find the next space (spaces seprarate commands)
        int spacePos = line.find(' ', pos);
        if (spacePos==-1){
            //if no space is found, this is the last token
            spacePos=(int)line.size();
        }

        //Extract one operation token, e.g., "Aaaa"
        string op=line.substr(pos,spacePos-pos);
        //Move to the next position after the space
        pos=spacePos+1;

        //Skip empty tokens(which can occur due to consecutive space)
        if (op.size()<2)continue;

        //5)Parse the operation: the first character is the command('A' for add, 'D' for delete)
        //  and the rest is the word
        char cmd=op[0];          //e.g., 'A'
        string word=op.substr(1);//e.g., "aaa"

        //6)Compute the hash index:
        //  According to the problem: hash function=(last letter of the word, lowercase)-'a'
        //  example: "apple"➡️ last letter 'e', 'e'-'a'= 4 ➡️ index 4
        //  example: "pear"➡️ last letter 'r', 'r'-'a'= 17 ➡️ index 17
        int lastIndex = (int)word.size()-1;//position of the last character
        int idx=word[lastIndex]-'a';       //range 0..25
        //To prevent infinite loops, remember the starting index
        int start=idx;

        //=========Case 1:Insert(Axxx)==========
        if (cmd=='A'){
            //De-duplication behavior is handled within the loop below:
            //Linear probing: starting from idx, check the slot state:
            // - if "never"or "tombstone": directly insert and stop.
            // - if "occupied":
            //      * If the same word already exists, do nothing and stop.
            //      * Otherwise, move one step forward (idx=(idx+1)%26)and continue checking.
            while(true){
                //Case 1: slot never used or a reusable tombstone
                if (status[idx]=="never"||status[idx]=="tombstone"){
                    table[idx]=word;        //place the word into this slot
                    status[idx]="occupied"; //mark slot as occupied
                    break;                  //insertion complete
                }

                //Case 2: slot already occupied
                if (status[idx]=="occupied") {
                    //If the same word already exists, no insertion needed
                    if (table[idx]==word){
                        //Do nothing and stop
                        break;
                    }
                    //Otherwise, collision occurred: move to the next slot(linear probing)
                    idx=(idx+1)%26;
                    //If we circle back to the starting point, the table if full
                    //(though the problem guarantees at most 26 words, add a safety check)
                    if(idx == start){
                        break;//exit the loop and give up this insertion
                    }
                }else {
                    //This branch should theoretically never be reached
                    //(since there are only three possible status),
                    //but is included as a defensive safeguard.
                    idx=(idx+1)%26;
                    if(idx==start) break;
                }
            }
        }
        //============Case 2: Delete (Dxxx)=============
        else if(cmd =='D'){
            //Deletion = first locate the word using linear probing
            // Search rules:
            //    - If encountering "never": this region has never been used -> definitely not found-> stop
            //    - If encountering "occupied" and table[idx]==word->found->mark as tombstone->stop
            //    - If encountering "tombstone" or "occupied"(but with a different word)->continue probing
            while(true){
                if (status[idx]=="never"){
                    //Never used ->the probe chain ends here->target doesn't exist
                    break;//not found, stop
                }
                if(status[idx]=="occupied"&&table[idx]==word){
                    //Found the word to be delete
                    status[idx]="tombstone";//mark as tombstone (keeps probe chain intact)
                    table[idx]="";          //clear content(optional, clearer this way)
                    break;                  //deletion complete
                }
                //Not found yet->continue probing
                idx=(idx+1)%26;
                if (idx==start){
                    //Scanned the entire table but not found
                    break;
                }
            }
        } 
        //Other commands (non A/D)are ignored according to the problem description

    }
    //7)After executing all operations, scan the entire table from a->z
    //  For each "occupied" slot, output the stored word, separated by spaces
    bool firstOut = true;//controls spacing: no leading space before the first word
    for(int i=0;i<26;i++){
        if (status[i]=="occupied"){
            if(!firstOut)cout<<' ';
            cout<<table[i];
            firstOut = false;
        }
    }
    cout<<'\n';//print a newline at the end
    return 0;

}