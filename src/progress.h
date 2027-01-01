/* Save only after a new record or title. Save data is independent of mesh
   order. Avoid overwriting an unrecognised file, even on another VMU. */
#include <stdlib.h>
#ifndef BRASIL_GT_HOST
#include <dc/vmu_pkg.h>
#include <dc/vmufs.h>
#define SAVE_NAME "BRGT1999.VMS"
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
static int pack_profile(const Profile *src,uint8_t **raw,int *len){
    uint8_t icon[512];make_icon(icon);
    vmu_pkg_t pkg;
    memset(&pkg,0,sizeof pkg);
    strcpy(pkg.desc_short,"Brasil GT 1999");
    strcpy(pkg.desc_long,"Brasil GT - Garagem e recordes");
    strcpy(pkg.app_id,"BRASILGT");
    pkg.icon_cnt=1;pkg.icon_data=icon;
    pkg.icon_pal[1]=0xf124;pkg.icon_pal[2]=0xfffe;pkg.icon_pal[3]=0xffc4;
    pkg.data=(const uint8_t*)src;pkg.data_len=sizeof *src;
    return vmu_pkg_build(&pkg,raw,len);
}
/* The standard VMS header is 128 bytes. Our one icon uses 512 bytes and
   the save has no eyecatch. Rebuild to verify the complete package
   including its checksum before trusting a stored reward. */
static int read_profile(maple_device_t *vmu,Profile *out){
    void *data=NULL;int len=0;
    if(vmufs_read(vmu,SAVE_NAME,&data,&len)<0)return 0;
    int ok=0;
    if(len>=(int)(640+sizeof *out)){
        Profile saved;
        memcpy(&saved,(uint8_t*)data+640,sizeof saved);
        uint8_t *known=NULL;int bytes=0;
        if(saved.format==PROFILE_ID && saved.titles<16 && saved.starters<16 &&
           saved.gold<65536 && pack_profile(&saved,&known,&bytes)==0){
            if(bytes<=len && bytes>=640+(int)sizeof saved && !memcmp(known,data,bytes)){
                *out=saved;ok=1;
            }
            free(known);
        }
    }
    free(data);
    return ok?1:-1;
}
static void load_profile(void){
    maple_device_t *vmu=maple_enum_type(0,MAPLE_FUNC_MEMCARD);
    if(!vmu)return;
    int ok=read_profile(vmu,&profile);
    save_note=ok>0?"VMU   /   CARREGADO":ok<0?"VMU   /   ERRO DE LEITURA":"VMU   /   NOVO JOGO";
}
static void save_profile(void){
    maple_device_t *vmu=maple_enum_type(0,MAPLE_FUNC_MEMCARD);
    if(!vmu){save_note="SEM VMU   /   SESSAO";return;}
    Profile prev;
    int ok=read_profile(vmu,&prev);
    if(ok<0){save_note="VMU   /   ARQUIVO INVALIDO";return;}
    if(ok>0){
        /* A card could have been changed while racing. */
        if((prev.titles&~profile.titles)||(prev.gold&~profile.gold)||(prev.starters&~profile.starters)){
            save_note="VMU   /   OUTRO PERFIL";return;
        }
        for(int i=0;i<ROUTES;i++)if(prev.records[i]&&
               (!profile.records[i]||prev.records[i]<profile.records[i])){
            save_note="VMU   /   OUTRO PERFIL";return;
        }
        if(!memcmp(&prev,&profile,sizeof prev))return;
    }
    uint8_t *raw=NULL;int bytes=0;
    save_note="VMU   /   FALHA AO SALVAR";
    if(pack_profile(&profile,&raw,&bytes)==0){
        if(vmufs_write(vmu,SAVE_NAME,raw,bytes,ok?VMUFS_OVERWRITE:0)==0){
            Profile check;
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
