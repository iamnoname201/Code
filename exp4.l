%{
#include<stdio.h>
%}

IDENTIFIER	[a-zA-Z_][a-zA-Z0-9_]*
KEYWORD		"auto"|"break"|"case"|"char"|"const"|"continue"|"default"|"do"|"double"|"else"|"enum"|"extern"|"float"|"for"|"goto"|"if"|"inline"|"int"|"long"|"register"|"restrict"|"return"|"short"|"signed"|"sizeof"|"static"|"struct"|"switch"|"typedef"|"union"|"unsigned"|"void"|"volatile"|"while"
OPERATOR	"+"|"-"|"*"|"/"|"%"|"**"|"="|">"|"<"|"<="|">="|"++"|"--"|"."
SYMBOL		";"|","|"("|")"|"{"|"}"|"["|"]"|"#"
NUMBER 		[0-9]+(\.[0-9]+)?


%%
"#".*		{printf("\n%s is a Header File",yytext);}
"//".*		{printf("\n%s is a Comment",yytext);}
{OPERATOR}	{printf("\n%s is an Operator",yytext);}
{SYMBOL}	{printf("\n%s is a Symbol",yytext);}
{KEYWORD}	{printf("\n%s is a Keyword",yytext);}
{NUMBER}	{printf("\n%s is a Number",yytext);}
{IDENTIFIER}	{printf("\n%s is an Identifier",yytext);}
\".*\"		{printf("\n%s is a String",yytext);}
%%

int yywrap() 
{
    return 1;
}

int main(void)
{
	printf("Enter the code: ");
	yylex();
	return 0;
}
