#include "matrix2.hpp"
#include "core/hook.hpp"
#include <cmath>
#include <cstring>
namespace foundation {
void Invert_Matrix2(const float* input,float* output) {
    float matrix[2][2]; std::memcpy(matrix,input,sizeof(matrix));
    output[0]=1; output[1]=0; output[2]=0; output[3]=1;
    for(int pivot=0;pivot<2;++pivot) {
        if(pivot==0 && std::fabs(matrix[0][0])<std::fabs(matrix[1][0])) {
            for(int col=0;col<2;++col) {
                const float value=matrix[0][col]; matrix[0][col]=matrix[1][col]; matrix[1][col]=value;
            }
            const float a=output[0],b=output[1]; output[0]=output[2]; output[2]=a; output[1]=output[3]; output[3]=b;
        }
        if(matrix[pivot][pivot]==0.0f) { output[0]=1; output[1]=0; output[2]=0; output[3]=1; return; }
        const float inverse=1.0f/matrix[pivot][pivot];
        const float a=inverse*matrix[pivot][0],b=inverse*matrix[pivot][1];
        const float c=inverse*output[pivot*2],d=inverse*output[pivot*2+1];
        matrix[pivot][0]=a; matrix[pivot][1]=b; output[pivot*2]=c; output[pivot*2+1]=d;
        const int other=1-pivot; const float factor=matrix[other][pivot];
        output[other*2]=output[other*2]-factor*output[pivot*2];
        output[other*2+1]=output[other*2+1]-factor*output[pivot*2+1];
        matrix[other][0]=matrix[other][0]-factor*matrix[pivot][0];
        matrix[other][1]=matrix[other][1]-factor*matrix[pivot][1];
    }
}
}
REIMPL_REPLACE(0x140238620,foundation::Invert_Matrix2);
