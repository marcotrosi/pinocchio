#include <unistd.h>
#include "test_helper.h"

int FailCnt = 0;

// report macros, use file and line of the calling function <<<
#if NOCOLOR == false
   #define CLRRED  "\e[91m"
   #define CLRGRN  "\e[92m"
   #define CLROFF  "\e[0m"
#else
   #define CLRRED  ""
   #define CLRGRN  ""
   #define CLROFF  ""
#endif

#define PASSED printf("%s:%zu: %spassed%s\n", file, line, CLRGRN, CLROFF)
#define FAILED (FailCnt++, fprintf(stderr,"%s:%zu: %sfailed%s\n", file, line, CLRRED, CLROFF))
// >>>

// isEqualStr <<<
static bool isEqualStr(string a, string b)
{
   if(a == b)
   {
      return true;
   }

   if((a == NULL) || (b == NULL))
   {
      return false;
   }

   return (strcmp(a, b) == 0);
} // >>>

// isEqualFloat <<<
static bool isEqualFloat(long double a, long double b, long double e)
{
   long double Diff = a - b;

   if(Diff < 0)
   {
      Diff = -Diff;
   }

   return (Diff < e);
} // >>>

// test_string <<<
void test_string(string just, string must, char *file, size_t line)
{
   if(isEqualStr(just, must))
   {
      PASSED;
   }
   else
   {
      FAILED;
      fprintf(stderr, "\tmust: '%s'\n", (must) ? must : "NULL");
      fprintf(stderr, "\tjust: '%s'\n", (just) ? just : "NULL");
   }
} // >>>

// test_new <<<
void test_new(string just, string must, char *file, size_t line)
{
   test_string(just, must, file, line);
   free(just);
} // >>>

// test_uint <<<
void test_uint(unsigned long long int just, unsigned long long int must, char *file, size_t line)
{
   if(just == must)
   {
      PASSED;
   }
   else
   {
      FAILED;
      fprintf(stderr, "\tmust: %llu\n", must);
      fprintf(stderr, "\tjust: %llu\n", just);
   }
} // >>>

// test_sint <<<
void test_sint(signed long long int just, signed long long int must, char *file, size_t line)
{
   if(just == must)
   {
      PASSED;
   }
   else
   {
      FAILED;
      fprintf(stderr, "\tmust: %lld\n", must);
      fprintf(stderr, "\tjust: %lld\n", just);
   }
} // >>>

// test_float <<<
void test_float(long double just, long double must, char *file, size_t line)
{
   if(isEqualFloat(just, must, 0.0001))
   {
      PASSED;
   }
   else
   {
      FAILED;
      fprintf(stderr, "\tmust: %Lf\n", must);
      fprintf(stderr, "\tjust: %Lf\n", just);
   }
} // >>>

// capture stdout <<<
static FILE *CaptureFile = NULL;
static int   SavedStdout = -1;

void capture_begin(void)
{
   fflush(stdout);
   CaptureFile = tmpfile();
   SavedStdout = dup(STDOUT_FILENO);
   if((CaptureFile == NULL) || (SavedStdout == -1))
   {
      perror("capture_begin");
      exit(2);
   }
   dup2(fileno(CaptureFile), STDOUT_FILENO);
}

string capture_end(void)
{
   char Buffer[256];

   fflush(stdout);
   dup2(SavedStdout, STDOUT_FILENO);
   close(SavedStdout);

   rewind(CaptureFile);
   size_t Read = fread(Buffer, 1, sizeof(Buffer)-1, CaptureFile);
   Buffer[Read] = '\0';
   fclose(CaptureFile);

   return str(Buffer);
} // >>>

// vim: fmr=<<<,>>> fdm=marker
