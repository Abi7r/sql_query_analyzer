#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

#define MAX_QUERY_LEN 1000
#define MAX_TOKEN_LEN 200

typedef struct{
    char query_type[20];
    char tables[MAX_TOKEN_LEN];
    char columns[MAX_TOKEN_LEN];
    char where_clause[MAX_TOKEN_LEN];
    char join_info[MAX_TOKEN_LEN];
    int has_where;
    int has_join;
    int column_count;

}ParsedQuery;

void parse_query(char* query,ParsedQuery* parsed);
void analyze_query(ParsedQuery* parsed);
void estimate_complexity(ParsedQuery* parsed);
void to_upper(char* str);
void trim(char* str);
int count_columns(char* columns);


int main(){
    char query[MAX_QUERY_LEN];
    ParsedQuery parsed;
    int choice;
printf("=============================================\n");
printf("     SQL QUERY ANALYZER v1.0                \n");
printf("     Simple Query Parser & Optimizer        \n");
printf("=============================================\n\n");
while(1){

    printf("\n===MENU===\n");
printf("1. Analyze a query\n");
printf("2. Test with sample queries\n");
printf("3.Exit\n");
printf("Enter choice:");
scanf("%d",&choice);
getchar();

if(choice==3){
    printf("Goodbye!\n");
    break;
}
if(choice==1){
    printf("\nEnter SQL query (single line):\n");
    fgets(query,MAX_QUERY_LEN,stdin);
    query[strcspn(query,"\n")]=0;
    memset(&parsed,0,sizeof(ParsedQuery));
    
    parse_query(query,&parsed);
    analyze_query(&parsed);
}
else if(choice==2){
    char* tests[]={
        "SELECT name,age FROM students WHERE age > 18",
        "SELECT * FROM employees",
        "SELECT u.name,o.amount FROM users u JOIN orders o ON u.id = o.user_id WHERE o.amount>1000",
        "SELECT COUNT(*) FROM products WHERE price <500"

    };
    for(int i=0;i<4;i++){
        printf("\n\n--- Test Query %d ---\n",i+1);
        printf("Query: %s\n\n",tests[i]);
        memset(&parsed,0,sizeof(ParsedQuery));
        parse_query(tests[i],&parsed);
        analyze_query(&parsed);
    }
}
}
return 0;
}

void to_upper(char* str){
    for(int i=0;str[i];i++){
        str[i]=toupper(str[i]);
    }
}

void trim(char* str){
    int i=0,j=0;

    while(str[i] && isspace(str[i])) i++;

    while(str[i]){
        str[j++]=str[i++];
    }
    str[j]='\0';
    j--;

    while(j>=0 && isspace(str[j])){
        str[j--]='\0';
    }
}

int count_columns(char* columns){
    if(strcmp(columns,"*")==0) return -1;
    int count=1;

    for (int i=0;columns[i];i++){
        if(columns[i]==',') count++;
    }
    return count;
}
void parse_query(char* query,ParsedQuery* parsed){
    char query_copy[MAX_QUERY_LEN];

    strcpy(query_copy,query);

    char* token;
    char* rest=query_copy;
    
    token=strtok_r(rest," ",&rest);
    if(token){
        strcpy(parsed->query_type,token);
        to_upper(parsed->query_type);
    }
    if(strcmp(parsed->query_type,"SELECT")==0){
        char columns_part[MAX_TOKEN_LEN]="";
        while((token=strtok_r(NULL," ",&rest))!=NULL){
            if(strcmp(token,"FROM")==0||strcmp(token,"from")==0) break;
            strcat(columns_part,token);
            strcat(columns_part," ");
        }
        trim(columns_part);
        strcpy(parsed->columns,columns_part);
        parsed->column_count=count_columns(parsed->columns);

        token=strtok_r(NULL," ",&rest);
        if(token){
            strcpy(parsed->tables,token);
        }
        char* where_pos=strstr(rest,"WHERE");
        if(!where_pos) where_pos=strstr(rest,"where");
        if(where_pos){
            parsed->has_where=1;
            strcpy(parsed->where_clause,where_pos+6);
            trim(parsed->where_clause);
            *where_pos='\0';
        }
        char* join_pos=strstr(rest,"JOIN");
        if(!join_pos) join_pos=strstr(rest,"join");
        if(join_pos){
            parsed->has_join=1;
            strcpy(parsed->join_info,join_pos);
            trim(parsed->join_info);

        }
    }
}
void analyze_query(ParsedQuery* parsed){
printf("\n=============================================\n");
printf("         QUERY ANALYSIS REPORT              \n");
printf("=============================================\n\n");

    printf("Query Type:     %s\n",parsed->query_type);
    printf("Target Table:       %s\n",parsed->tables);

    if(strlen(parsed->columns)>0){
        printf("Columns:        %s\n",parsed->columns);
        if(parsed->column_count>0){
            printf("Column Count:       %d\n",parsed->column_count);
        }else if(parsed->column_count==-1){
            printf("Column Count:       ALL(*)\n");
        }
    }
    if(parsed->has_where){
        printf("Filter (WHERE):  %s\n",parsed->where_clause);
    }else{
        printf("Filter (WHERE): None\n");
    }
    if(parsed->has_join){
        printf("Join operation:     Yes\n");
        printf("Join Details:       %s\n",parsed->join_info);
    }else{
        printf("Join Operation:     No\n");
    }
    printf("\n--Execution Stratefy ---\n");

    if(parsed->has_join){
         printf("⚠  Multiple tables involved (JOIN operation)\n");
        printf("⚠  Will need to combine data from multiple sources\n");
        printf("⚠  Index on join columns recommended\n");
    }  if(parsed->has_where) {
        printf("✓  WHERE clause detected\n");
        printf("✓  Likely to use index on filtered column\n");
        printf("✓  Estimated rows: FILTERED (not full scan)\n");
        printf("✓  Performance: GOOD (if indexed)\n");
    } else {
        printf("✗  No WHERE clause\n");
        printf("✗  Will perform FULL TABLE SCAN\n");
        printf("✗  All rows will be read from disk\n");
        printf("✗  Performance: SLOW (for large tables)\n");
    }
    
    if(parsed->column_count == -1) {
        printf("⚠  SELECT * detected\n");
        printf("⚠  Fetching all columns (may be inefficient)\n");
        printf("⚠  Better to specify only needed columns\n");
    } else if(parsed->column_count > 0) {
        printf("✓  Specific columns selected (%d columns)\n", parsed->column_count);
        printf("✓  Efficient - only fetching needed data\n");
    }
estimate_complexity(parsed);
}
void estimate_complexity(ParsedQuery* parsed){
    printf("\n---Complexity Analysis ---\n");

    int complexity_score=0;

    complexity_score+=1;

    if(parsed->has_where){
        complexity_score+=2;

    }else{
        complexity_score+=5;
    }

    if(parsed->has_join){
        complexity_score+=5;
    }
    if(parsed->column_count==-1){
        complexity_score+=1;
    }
        printf("Complexity Score:  %d/10\n", complexity_score);
    
    if(complexity_score <= 3) {
        printf("Complexity Level:  ★★★★★ EXCELLENT\n");
        printf("Expected Speed:    Very Fast\n");
    } else if(complexity_score <= 5) {
        printf("Complexity Level:  ★★★★☆ GOOD\n");
        printf("Expected Speed:    Fast\n");
    } else if(complexity_score <= 7) {
        printf("Complexity Level:  ★★★☆☆ MEDIUM\n");
        printf("Expected Speed:    Moderate\n");
    } else {
        printf("Complexity Level:  ★★☆☆☆ SLOW\n");
        printf("Expected Speed:    Slow (optimization needed)\n");
    }

     printf("\n--- Optimization Recommendations ---\n");

     if(!parsed->has_where && !parsed->has_join){
        printf(" • Consider adding WHERE clause to filter data\n");
        printf("> Add indexes on frequently queried columns\n");
     }
      
    if(parsed->column_count == -1) {
        printf("• Specify exact columns instead of SELECT *\n");
        printf("• This reduces data transfer and memory usage\n");
    }
    
    if(parsed->has_join) {
        printf("• Ensure JOIN columns are indexed\n");
        printf("• Consider query order (smaller table first)\n");
    }
    
    if(parsed->has_where) {
        printf("• Ensure WHERE clause columns are indexed\n");
        printf("• Use appropriate data types for comparisons\n");
    }
}
