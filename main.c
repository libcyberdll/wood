#define _DEFAULT_SOURCE
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <ctype.h>
#ifdef _WIN32
/* MinGW does not consistently expose POSIX lstat/S_ISLNK. */
#define lstat stat
#ifndef S_ISLNK
#define S_ISLNK(mode) 0
#endif
#include <io.h>
#define isatty _isatty
#define fileno _fileno
#else
#include <unistd.h>
#endif
#define RESET "\033[0m"
#define YELLOW "\033[1;33m"
#define GREEN "\033[1;32m"
#define CYAN "\033[1;36m"
#define RED "\033[1;31m"
#define MAGENTA "\033[1;35m"
typedef struct { char *name; int is_dir; int is_link; int is_exec; } Entry;
static int show_hidden = 0, use_color = 0, max_depth = -1;
static int compare_entries(const void *a, const void *b) {
 const Entry *x=(const Entry *)a,*y=(const Entry *)b;
#ifdef _WIN32
 return _stricmp(x->name,y->name);
#else
 return strcasecmp(x->name,y->name);
#endif
}
static int has_extension(const char *name,const char *extensions) {
 const char *dot=strrchr(name,'.'); if(!dot)return 0;
 char ext[32]; size_t n=strlen(dot); if(n>=sizeof(ext))return 0;
 for(size_t i=0;i<=n;++i)ext[i]=(char)tolower((unsigned char)dot[i]);
 const char *p=extensions;
 while(*p){size_t len=strcspn(p," ");if(strlen(ext)==len&&!strncmp(ext,p,len))return 1;p+=len;while(*p==' ')++p;}
 return 0;
}
static const char *entry_color(const Entry *e) {
 if(e->is_dir)return YELLOW;
 if(e->is_link)return CYAN;
 if(e->is_exec)return GREEN;
 if(has_extension(e->name,".zip .7z .rar .tar .gz .bz2 .xz"))return RED;
 if(has_extension(e->name,".png .jpg .jpeg .gif .bmp .webp .ico"))return MAGENTA;
 if(has_extension(e->name,".mp3 .wav .flac .ogg .aac"))return CYAN;
 if(has_extension(e->name,".mp4 .mkv .avi .mov .webm"))return MAGENTA;
 return "";
}
static void print_entry_name(const Entry *e) {
 const char *c=entry_color(e);if(use_color&&c[0])printf("%s%s%s",c,e->name,RESET);else printf("%s",e->name);
 if(e->is_dir)putchar('/');
}
static char *join_path(const char *parent,const char *name) {
 size_t a=strlen(parent),b=strlen(name);int sep=a>0&&parent[a-1]!='/'&&parent[a-1]!='\\';
 char *r=(char *)malloc(a+(size_t)sep+b+1);if(!r)return NULL;memcpy(r,parent,a);if(sep)r[a++]='/';memcpy(r+a,name,b+1);return r;
}
static void free_entries(Entry *e,size_t n){for(size_t i=0;i<n;++i)free(e[i].name);free(e);}
static int read_entries(const char *path,Entry **out,size_t *out_count) {
 DIR *d=opendir(path);if(!d){fprintf(stderr,"wood: cannot access '%s': %s\n",path,strerror(errno));return 0;}
 Entry *e=NULL;size_t n=0,cap=0;struct dirent *item;
 while((item=readdir(d))!=NULL){
  if(!strcmp(item->d_name,".")||!strcmp(item->d_name,".."))continue;
  if(!show_hidden&&item->d_name[0]=='.')continue;
  char *full=join_path(path,item->d_name);if(!full){fprintf(stderr,"wood: out of memory\n");closedir(d);free_entries(e,n);return 0;}
  struct stat st;int ok=lstat(full,&st)==0;if(!ok){free(full);continue;}
  if(n==cap){size_t next=cap?cap*2:16;Entry *g=(Entry *)realloc(e,next*sizeof(*e));if(!g){fprintf(stderr,"wood: out of memory\n");closedir(d);free_entries(e,n);return 0;}e=g;cap=next;}
  e[n].name=strdup(item->d_name);if(!e[n].name){fprintf(stderr,"wood: out of memory\n");closedir(d);free_entries(e,n);return 0;}
  e[n].is_link=S_ISLNK(st.st_mode);e[n].is_dir=S_ISDIR(st.st_mode);
#ifdef _WIN32
  e[n].is_exec=has_extension(item->d_name,".exe .com .bat .cmd .ps1");
#else
  e[n].is_exec=access(full,X_OK)==0;
#endif
  free(full);++n;
 }
 closedir(d);qsort(e,n,sizeof(*e),compare_entries);*out=e;*out_count=n;return 1;
}
static void print_tree(const char *path,const char *prefix,int depth) {
 if(max_depth>=0&&depth>max_depth)return;
 Entry *e=NULL;size_t n=0;
 if(!read_entries(path,&e,&n))return;
 for(size_t i=0;i<n;++i){
  int last=i+1==n;printf("%s%s",prefix,last?"\x60-- ":"|-- ");print_entry_name(&e[i]);putchar('\n');
  if(e[i].is_dir&&(max_depth<0||depth<max_depth)){
   char *child=join_path(path,e[i].name);if(!child){fprintf(stderr,"wood: out of memory\n");continue;}
   size_t len=strlen(prefix);char *next=(char *)malloc(len+5);
   if(!next){fprintf(stderr,"wood: out of memory\n");free(child);continue;}
   memcpy(next,prefix,len);memcpy(next+len,last?"    ":"|   ",5);print_tree(child,next,depth+1);free(next);free(child);
  }
 }
 free_entries(e,n);
}
static void print_help(const char *p){
 printf("Usage: %s [OPTIONS] [DIRECTORY]\n\n",p);
 puts("Display a colored, recursive tree of files and directories.");
 puts("Entries are sorted alphabetically. Hidden entries are skipped by default.");
 puts("");
 puts("Options:");
 puts("  -a, --all             Include hidden entries (names beginning with '.')");
 puts("  -L, --level NUM       Limit recursion depth (0 shows only the root)");
 puts("      --color=WHEN      Set color output: auto, always, or never");
 puts("  -h, --help, -help     Show this help and exit");
 puts("");
 puts("Color legend:");
 puts("  Yellow  Directories");
 puts("  Green   Executable files");
 puts("  Red     Archives");
 puts("  Magenta Images and videos");
 puts("  Cyan    Symbolic links and audio files");
 puts("");
 puts("Examples:");
#ifdef _WIN32
 const char *command = "./wood.exe";
#else
 const char *command = "./wood";
#endif
 printf("  $ %s                 Show the current directory\n",command);
 printf("  $ %s /path/to/folder Show a specific directory\n",command);
 printf("  $ %s -a              Include hidden entries\n",command);
 printf("  $ %s -L 2            Show up to two directory levels\n",command);
 printf("  $ %s --color=always  Force colored output\n",command);
 printf("  $ %s --color=never   Disable colored output\n",command);
 printf("  $ %s -a -L 3         Combine options\n",command);
 puts("");
 puts("Color is automatic in interactive terminals. The NO_COLOR environment");
 puts("variable disables automatic color output.");
}
int main(int argc,char **argv) {
 const char *root=".";int root_set=0,color_mode=0;
 for(int i=1;i<argc;++i){
  if(!strcmp(argv[i],"-a")||!strcmp(argv[i],"--all"))show_hidden=1;
  else if(!strcmp(argv[i],"-h")||!strcmp(argv[i],"--help")||!strcmp(argv[i],"-help")){print_help(argv[0]);return 0;}
  else if(!strcmp(argv[i],"-L")||!strcmp(argv[i],"--level")){
   if(++i>=argc){fprintf(stderr,"wood: option requires a number\n");return 2;}
   char *end=NULL;long v=strtol(argv[i],&end,10);if(!end||*end||v<0||v>100000){fprintf(stderr,"wood: invalid depth: %s\n",argv[i]);return 2;}max_depth=(int)v;
  }else if(!strncmp(argv[i],"--color=",8)){
   const char *m=argv[i]+8;if(!strcmp(m,"always"))color_mode=1;else if(!strcmp(m,"never"))color_mode=2;else if(!strcmp(m,"auto"))color_mode=0;else{fprintf(stderr,"wood: invalid color mode: %s\n",m);return 2;}
  }else if(argv[i][0]=='-'){fprintf(stderr,"wood: unknown option: %s\n",argv[i]);return 2;}
  else if(!root_set){root=argv[i];root_set=1;}else{fprintf(stderr,"wood: too many directory arguments\n");return 2;}
 }
 use_color=color_mode==1||(color_mode==0&&isatty(fileno(stdout))&&getenv("NO_COLOR")==NULL&&(!getenv("TERM")||strcmp(getenv("TERM"),"dumb")!=0));
 struct stat st;if(stat(root,&st)!=0||!S_ISDIR(st.st_mode)){fprintf(stderr,"wood: '%s' is not an accessible directory\n",root);return 1;}
 printf("%s\n",root);print_tree(root,"",1);return 0;
}
