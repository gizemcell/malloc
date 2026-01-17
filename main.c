#include <sys/types.h>
#include <unistd.h>


//each chunk information

void *base=NULL;
struct block_label{
    //4 bytes for 32 bit
    struct block_label *nextChunk;
    // 4 byte
    int free;
    // 4 byte
    size_t sizeOfChunk;
    char data[1];
};
#define LABEL_SIZE sizeof(struct block_label)
void *malloc(size_t size){
    void *oldBreak=sbrk(0);
    if(sbrk(size)== (void *)-1){
        return NULL;
    }
    return oldBreak;

}
//traversing linked list
//last => block_label turunde bir veriyi point eden bir pointer tutar
struct block_label *findEmptySpace(struct block_label **last,size_t desiredSize){
    struct block_label *currentPoint=base;
    while(currentPoint && (currentPoint->free==0 || currentPoint->sizeOfChunk<desiredSize)){
        *last=currentPoint;
        currentPoint=currentPoint->nextChunk;
    }
    return currentPoint;
}
//when no space left
struct block_label* extend_heap(struct block_label**last,size_t size){
    //bu nasil struct type oluyor anlamadim
    struct block_label* oldBreak=sbrk(0);
    if(sbrk(size+LABEL_SIZE)==(void *)-1){
        return NULL;
    }
    oldBreak->sizeOfChunk=size;
    oldBreak->nextChunk=NULL;
    oldBreak->free=0;
    //surasi pek olmadi ya , baska bir null kontrolu yapabiliriz
    if(last){
        (*last)->nextChunk=oldBreak;
    }
    return oldBreak;

}
#define CHUNK_SIZE 12
void split_chunk(struct block_label *emptySpace,size_t size){
    struct block_label *newLabel;
    //burayi anlamadim, neden datadan aldik.
    newLabel=(*emptySpace).data+size;
    (*newLabel).nextChunk=(*emptySpace).nextChunk;
    (*emptySpace).nextChunk=newLabel;
    (*emptySpace).sizeOfChunk=size;
    (*emptySpace).free=0;
    (*newLabel).free=1;
    //neden label_size kullanmadik
    (*newLabel).sizeOfChunk=(*emptySpace).sizeOfChunk-size-CHUNK_SIZE;
}

void *malloc(size_t desiredSize){
    struct block_label **last;
    if(!base){
        //base in struct tipinde olmasi gerekmez mi?
        base=extend_heap(last,desiredSize);
        return base;
    }else{
        struct block_label *emptySpace=findEmptySpace(last,desiredSize);
        if(emptySpace){
            split_chunk(emptySpace,desiredSize);
            return emptySpace;

        }else{
            return extend_heap(last,desiredSize);
        }
    }
}


int main(){

}