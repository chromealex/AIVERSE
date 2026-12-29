#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/videodev2.h>
#include <poll.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
// Two devices: /dev/video0 has only metadata, /dev/video1 is a camera. FAKE=mode string changes answers.
enum { F0 = 900, F1 = 901 };
static unsigned char *buf[4]; static unsigned size_ = 0, w_, h_, pix_, stride_; static int queue[16], qn, frame, log_ = 0;
static const char *fake(void){const char*f=getenv("FAKE");return f?f:"";}
static int has(const char*w){return strstr(fake(),w)!=NULL;}
static int do_open(const char*p,int fl){ if(!strcmp(p,"/dev/video0"))return F0; if(!strcmp(p,"/dev/video1")){ if(has("busy")){errno=EBUSY;return -1;} fprintf(stderr,"open %x\n",fl&~O_LARGEFILE); return F1;} return -2; }
int open(const char*p,int fl,...){int r=do_open(p,fl); if(r!=-2)return r; static int(*o)(const char*,int,int);if(!o)o=dlsym(RTLD_NEXT,"open");va_list a;va_start(a,fl);int m=va_arg(a,int);va_end(a);return o(p,fl,m);}
int open64(const char*p,int fl,...){int r=do_open(p,fl); if(r!=-2)return r; static int(*o)(const char*,int,int);if(!o)o=dlsym(RTLD_NEXT,"open64");va_list a;va_start(a,fl);int m=va_arg(a,int);va_end(a);return o(p,fl,m);}
int close(int fd){ if(fd==F0||fd==F1){fprintf(stderr,"close %d\n",fd);return 0;} static int(*o)(int);if(!o)o=dlsym(RTLD_NEXT,"close");return o(fd);}
void*mmap(void*a,size_t n,int p,int f,int fd,off_t off){ if(fd==F1){fprintf(stderr,"mmap %zu %d %d %ld\n",n,p,f,(long)off);return buf[off/65536/256];} static void*(*o)(void*,size_t,int,int,int,off_t);if(!o)o=dlsym(RTLD_NEXT,"mmap");return o(a,n,p,f,fd,off);}
int munmap(void*a,size_t n){for(int i=0;i<4;++i)if(a==buf[i]&&a){fprintf(stderr,"munmap %d %zu\n",i,n);return 0;} static int(*o)(void*,size_t);if(!o)o=dlsym(RTLD_NEXT,"munmap");return o(a,n);}
int poll(struct pollfd*p,nfds_t n,int t){ if(n==1&&p->fd==F1){ if(p->events!=POLLIN)fprintf(stderr,"events %d\n",p->events); usleep(500); return 1;} static int(*o)(struct pollfd*,nfds_t,int);if(!o)o=dlsym(RTLD_NEXT,"poll");return o(p,n,t);}
int ioctl(int fd,unsigned long q,...){ va_list va;va_start(va,q);void*a=va_arg(va,void*);va_end(va);
 if(fd!=F0&&fd!=F1){static int(*o)(int,unsigned long,...);if(!o)o=dlsym(RTLD_NEXT,"ioctl");return o(fd,q,a);}
 static int intr; if(has("intr")&&++intr%3==0){errno=EINTR;return -1;}
 if(q==VIDIOC_QUERYCAP){struct v4l2_capability*c=a;memset(c,0,sizeof*c);strcpy((char*)c->card,fd==F0?"meta":"Fake Cam 0123456789012345678901");c->capabilities=V4L2_CAP_VIDEO_CAPTURE|V4L2_CAP_STREAMING|V4L2_CAP_DEVICE_CAPS;c->device_caps=fd==F0?V4L2_CAP_META_CAPTURE:V4L2_CAP_VIDEO_CAPTURE|V4L2_CAP_STREAMING;return 0;}
 if(q==VIDIOC_ENUM_FMT){struct v4l2_fmtdesc*f=a;static const unsigned k[]={V4L2_PIX_FMT_H264,V4L2_PIX_FMT_MJPEG,V4L2_PIX_FMT_YUYV,V4L2_PIX_FMT_NV12};if(f->index>=4||f->type!=1||has("nofmt")){errno=EINVAL;return -1;}f->pixelformat=k[f->index];return 0;}
 if(q==VIDIOC_ENUM_FRAMESIZES){struct v4l2_frmsizeenum*s=a; if(s->pixel_format==V4L2_PIX_FMT_NV12){ if(s->index)return errno=EINVAL,-1; s->type=V4L2_FRMSIZE_TYPE_STEPWISE;s->stepwise.max_width=has("odd")?33:320;s->stepwise.max_height=has("odd")?17:240;s->stepwise.min_width=s->stepwise.min_height=16;return 0;}
  static const int d[][2]={{640,480},{1280,720},{1920,1080}};if(s->index>=3)return errno=EINVAL,-1;s->type=V4L2_FRMSIZE_TYPE_DISCRETE;s->discrete.width=d[s->index][0];s->discrete.height=d[s->index][1];return 0;}
 if(q==VIDIOC_ENUM_FRAMEINTERVALS){struct v4l2_frmivalenum*i=a;if(i->index>=3)return errno=EINVAL,-1;i->type=i->index==1?V4L2_FRMIVAL_TYPE_CONTINUOUS:V4L2_FRMIVAL_TYPE_DISCRETE;i->discrete.numerator=i->index==2?1001:1;i->discrete.denominator=i->index==2?30000:(i->pixel_format==V4L2_PIX_FMT_YUYV?10:60)+i->width/640;return 0;}
 if(q==VIDIOC_S_FMT){struct v4l2_format*f=a;fprintf(stderr,"s_fmt %u %u %u %.4s %u\n",f->type,f->fmt.pix.width,f->fmt.pix.height,(char*)&f->fmt.pix.pixelformat,f->fmt.pix.field);if(has("fmtfail"))return errno=EBUSY,-1;if(has("switch"))f->fmt.pix.pixelformat=V4L2_PIX_FMT_H264;w_=f->fmt.pix.width;h_=f->fmt.pix.height;pix_=f->fmt.pix.pixelformat;if(!has("nostride"))f->fmt.pix.bytesperline=w_*(pix_==V4L2_PIX_FMT_YUYV?2:1)+(pix_==V4L2_PIX_FMT_MJPEG?0:32);stride_=f->fmt.pix.bytesperline?f->fmt.pix.bytesperline:w_*(pix_==V4L2_PIX_FMT_YUYV?2:1);if(has("full"))f->fmt.pix.quantization=V4L2_QUANTIZATION_FULL_RANGE;size_=pix_==V4L2_PIX_FMT_NV12?stride_*(h_+(h_+1)/2):stride_*h_;return 0;}
 if(q==VIDIOC_S_PARM){struct v4l2_streamparm*p=a;fprintf(stderr,"s_parm %u %u/%u\n",p->type,p->parm.capture.timeperframe.numerator,p->parm.capture.timeperframe.denominator);if(has("noparm"))return errno=ENOTTY,-1;p->parm.capture.timeperframe.denominator*=2;p->parm.capture.timeperframe.numerator*=has("half")?4:2;return 0;}
 if(q==VIDIOC_REQBUFS){struct v4l2_requestbuffers*r=a;fprintf(stderr,"req %u %u %u\n",r->count,r->type,r->memory);r->count=has("onebuf")?1:3;for(int i=0;i<4;++i)if(!buf[i])buf[i]=malloc(1920*1100*3);return 0;}
 if(q==VIDIOC_QUERYBUF){struct v4l2_buffer*b=a;if(has("noquery"))return errno=EINVAL,-1;b->length=size_;b->m.offset=b->index*65536u*256u;return 0;}
 if(q==VIDIOC_QBUF){struct v4l2_buffer*b=a;queue[qn++]=b->index;return 0;}
 if(q==VIDIOC_STREAMON){fprintf(stderr,"on %d\n",*(int*)a);return has("noon")?(errno=EIO,-1):0;}
 if(q==VIDIOC_STREAMOFF){fprintf(stderr,"off %d\n",*(int*)a);return 0;}
 if(q==VIDIOC_DQBUF){struct v4l2_buffer*b=a;if(b->type!=1||b->memory!=1)fprintf(stderr,"bad dq\n");if(frame%7==3){frame++;return errno=EAGAIN,-1;}if(frame>40)return errno=ENODEV,-1;if(!qn)return errno=EAGAIN,-1;int i=queue[0];memmove(queue,queue+1,sizeof(int)*(size_t)(--qn));b->index=i;b->bytesused=frame%11==5?100:size_;b->flags=frame%13==6?V4L2_BUF_FLAG_ERROR:0;b->timestamp.tv_sec=5000000000L+frame;b->timestamp.tv_usec=frame*1000+7;for(unsigned k=0;k<size_;++k)buf[i][k]=(unsigned char)((k*2654435761u>>13)+frame*17);
  if(pix_==V4L2_PIX_FMT_MJPEG){FILE*f=fopen("t.jpg","rb");b->bytesused=(unsigned)fread(buf[i],1,size_,f);fclose(f);}
  ++frame;return 0;}
 fprintf(stderr,"ioctl %lx\n",q);return errno=ENOTTY,-1;}
#include <dirent.h>
struct dirent*readdir(DIR*d){static int n;static struct dirent e;static struct dirent*(*o)(DIR*);if(!o)o=dlsym(RTLD_NEXT,"readdir");if(n<2){sprintf(e.d_name,"video%d",1-n++);e.d_type=DT_CHR;return &e;}void*r=o(d);if(!r)n=0;return r;}
struct dirent64*readdir64(DIR*d){static int n;static struct dirent64 e;static struct dirent64*(*o)(DIR*);if(!o)o=dlsym(RTLD_NEXT,"readdir64");if(n<2){sprintf(e.d_name,"video%d",1-n++);e.d_type=DT_CHR;return &e;}void*r=o(d);if(!r)n=0;return r;}
