%{
  #include<stdio.h>
  #include<string.h>
  #include<ctype.h>
  char substring[100];
%}
%%
.* { char *pos = yytext;
     while ((pos=strstr(pos,substring))!=NULL){
     for(int i=0;i<strlen(substring);i++){
         pos[i]=toupper(pos[i]);
         }
         pos+=strlen(substring);
         }
         printf("%s",yytext);
     }
%%
  int main()
  {
    printf("Enter the substring to convert:");
    scanf("%s",substring);
    printf("Enter the input string:\n");
    yylex();
    return 0;
  }
  int yywrap()
      {return 1;}
