#ifndef XCOM_H
#define XCOM_H

#define true  1
#define false 0
typedef char boolean;

typedef unsigned int uint;

#ifdef _WIN32   
    #define _EXPORT_ __declspec(dllexport)
#else
    #define _EXPORT_
#endif


#endif //XCOM_H