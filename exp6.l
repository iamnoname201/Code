%{
  #include "y.tab.h"
  
%}

%%
[0-9a-zA-Z]+ {yylval=atoi(yytext); return NUMBER;}
[ \t\n]    {/*ignore whitespace*/}
.       {return yytext[0];}
%%
int yywrap() {return 1;}
