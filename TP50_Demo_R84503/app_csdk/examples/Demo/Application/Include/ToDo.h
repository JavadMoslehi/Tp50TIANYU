#ifndef _TODO_H
#define _TODO_H

#define TODO(string)    //@TODO:string
#define TODOVAR(string, ...)        TODO('string, ##__VA_ARGS__')


#endif