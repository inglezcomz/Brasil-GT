/* Keep old VMU files byte-for-byte. The 0.9.7 payload is an exact
   prefix of the current structure and has no past_gold field. */
#include <stddef.h>
#define V99_SIZE offsetof(Profile,career)
_Static_assert(V99_SIZE==6280,"Unexpected legacy profile size");
#define V97_SIZE offsetof(Profile,past_gold)
_Static_assert(V97_SIZE==6276,"Unexpected 0.9.7 save layout");
_Static_assert(sizeof(Profile)+640<=14*512,"VMU allocation exceeded");
static int saved_this_frame;
static int valid_profile(const Profile *p){
    const Driver *d=&p->driver;
    if(!valid_career(&p->career))return 0;
    if(p->format!=PROFILE_ID||p->past_gold>16||p->titles>=16||p->starters>=16||p->gold>=65536||
       d->face>7||d->age<1||d->age>99||d->nation>=NATIONS||!d->name[0]||d->name[12])return 0;
    for(int i=0;i<CUPS;i++)if(p->podium[i]>3)return 0;
    for(int i=0;i<ROUTES;i++)if(p->ghosts[i].valid&&p->ghosts[i].car>=CARS)return 0;
    return 1;
}
static void migrate_profile(const Legacy *l, Profile *p){
    memset(p,0,sizeof *p);
    p->format=PROFILE_ID;p->titles=l->titles;p->starters=l->starters;p->gold=l->gold;
    for(int i=0;i<CUPS;i++)if(l->titles&(1u<<i))p->podium[i]=3;
    p->past_gold=count_bits(l->gold);p->gold=0;
}
/* Retire only the times and racing lines of replaced circuits.
   The earned gold still counts toward the car unlock. */
static int retire_layouts(Profile *p,int first){
    unsigned keep=(1u<<first)-1;
    if(p->gold>=65536)return 0;
    memset(&p->career,0,sizeof p->career);
    p->format=PROFILE_ID;
    p->past_gold+=count_bits(p->gold&~keep);
    p->gold&=keep;
    for(int r=first;r<ROUTES;r++){
        p->records[r]=0;
        memset(&p->ghosts[r],0,sizeof(Ghost));
    }
    return valid_profile(p);
}
static int import_97(Profile *p){
    if(p->format!=PREVIOUS_ID)return 0;
    p->past_gold=0;
    return retire_layouts(p,4);
}
static int import_98(Profile *p){
    return p->format==V98_ID&&p->past_gold<=8&&retire_layouts(p,8);
}
static int import_99(Profile *p){
    return p->format==V99_ID&&p->past_gold<=12&&retire_layouts(p,12);
}
#include <stdlib.h>
#ifndef BRASIL_GT_HOST
#include <dc/vmu_pkg.h>
#include <dc/vmufs.h>
#define SAVE_NAME "BRGT910.VMS"
#define V99_NAME "BRGT99.VMS"
#define V98_NAME "BRGT98.VMS"
#define PREVIOUS_NAME "BRGT97.VMS"
#define OLD_NAME "BRGT1999.VMS"
static const char *save_note="SEM VMU   /   SESSAO";
static void make_icon(uint8_t *icon){
    for(int y=0;y<32;y++)for(int x=0;x<32;x+=2){
        int col=y<7 || y>=25 ? ((x/4+y/4)%2?1:2) : 1;
        if(y>=9 && y<23 && x>=6 && x<=26){
            int k=(x-6)/2;
            if(k!=5 && (glyph[k<5?6:19][(y-9)/2] & (16>>(k%6))))col=k<5?2:3;
        }
        icon[y*16+x/2]=col*17;
    }
}
static int pack_profile(const void *src,int size,uint8_t **raw,int *len){
    uint8_t icon[512];make_icon(icon);
    vmu_pkg_t pkg;
    memset(&pkg,0,sizeof pkg);
    strcpy(pkg.desc_short,"Brasil GT 1999");
    strcpy(pkg.desc_long,"Brasil GT - Garagem e recordes");
    strcpy(pkg.app_id,"BRASILGT");
    pkg.icon_cnt=1;pkg.icon_data=icon;
    pkg.icon_pal[1]=0xf124;pkg.icon_pal[2]=0xfffe;pkg.icon_pal[3]=0xffc4;
    pkg.data=(const uint8_t*)src;pkg.data_len=size;
    return vmu_pkg_build(&pkg,raw,len);
}
/* The standard VMS header is 128 bytes. Our one icon uses 512 bytes and
   the save has no eyecatch. Rebuild to verify the complete package
   including its checksum before trusting a stored reward. */
static int read_file(maple_device_t *vmu,const char *name,void *out,int size){
    void *data=NULL;int len=0;
    if(vmufs_read(vmu,name,&data,&len)<0)return 0;
    int ok=0;
    if(len>=640+size){
        uint8_t *known=NULL;int bytes=0;
        const void *part=(const uint8_t*)data+640;
        if(pack_profile(part,size,&known,&bytes)==0){
            if(bytes<=len && bytes>=640+size && !memcmp(known,data,bytes)){
                memcpy(out,part,size);ok=1;
            }
            free(known);
        }
    }
    free(data);
    return ok?1:-1;
}
static Profile check;
static int read_profile(maple_device_t *vmu,Profile *out){
    int ok=read_file(vmu,SAVE_NAME,out,sizeof *out);
    return ok==1&&!valid_profile(out)?-1:ok;
}
static void save_profile(void);
static void load_profile(void){
    maple_device_t *vmu=maple_enum_type(0,MAPLE_FUNC_MEMCARD);
    if(!vmu)return;
    int ok=read_profile(vmu,&check);
    if(ok==1)profile=check;
    if(!ok){
        int prior=read_file(vmu,V99_NAME,&check,V99_SIZE);
        if(prior){
            if(prior<0 || !import_99(&check)){save_note="VMU   /   ERRO DE LEITURA";return;}
            profile=check;
            save_profile();saved_this_frame=0;
            return;
        }
        prior=read_file(vmu,V98_NAME,&check,V99_SIZE);
        if(prior){
            if(prior<0 || !import_98(&check)){save_note="VMU   /   ERRO DE LEITURA";return;}
            profile=check;
            save_profile();saved_this_frame=0;
            return;
        }
        prior=read_file(vmu,PREVIOUS_NAME,&check,V97_SIZE);
        if(prior){
            if(prior<0 || !import_97(&check)){save_note="VMU   /   ERRO DE LEITURA";return;}
            profile=check;
            save_profile();saved_this_frame=0;
            return;
        }
        Legacy prev;
        if(read_file(vmu,OLD_NAME,&prev,sizeof prev)==1 && prev.format==0x31475442u &&
           prev.titles<16 && prev.starters<16 && prev.gold<65536){
            migrate_profile(&prev,&profile);
            save_note="VMU   /   PROGRESSO IMPORTADO";return;
        }
    }
    save_note=ok>0?"VMU   /   CARREGADO":ok<0?"VMU   /   ERRO DE LEITURA":"VMU   /   NOVO JOGO";
}
static void save_profile(void){
    if(!valid_profile(&profile))return;
    saved_this_frame=1;
    maple_device_t *vmu=maple_enum_type(0,MAPLE_FUNC_MEMCARD);
    if(!vmu){save_note="SEM VMU   /   SESSAO";return;}
    int ok=read_profile(vmu,&check);
    if(ok<0){save_note="VMU   /   ARQUIVO INVALIDO";return;}
    if(ok>0){
        save_note="VMU   /   OUTRO PERFIL";
        if(check.past_gold!=profile.past_gold||memcmp(&check.driver,&profile.driver,sizeof profile.driver)||
           (check.titles&~profile.titles)||(check.gold&~profile.gold)||
           (check.starters&~profile.starters))return;
        for(int i=0;i<4;i++)if(check.podium[i]>profile.podium[i])return;
        for(int i=0;i<ROUTES;i++)if(check.records[i]&&
               (!profile.records[i]||check.records[i]<profile.records[i]))return;
        if(!memcmp(&check,&profile,sizeof check)){save_note="VMU   /   SALVO";return;}
    }
    uint8_t *raw=NULL;int bytes=0;
    save_note="VMU   /   FALHA AO SALVAR";
    if(pack_profile(&profile,sizeof profile,&raw,&bytes)==0){
        if(vmufs_write(vmu,SAVE_NAME,raw,bytes,ok?VMUFS_OVERWRITE:0)==0){
            if(read_profile(vmu,&check)==1 && !memcmp(&check,&profile,sizeof check))
                save_note="VMU   /   SALVO";
        }
        free(raw);
    }
}
#else
static const char *save_note="TESTE LOCAL";
static void load_profile(void){}
static void save_profile(void){}
#endif
