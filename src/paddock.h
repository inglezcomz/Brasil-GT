/* The paddock has its own presentation, using the same portraits and font. */
static void line_fit(int x,int y,int width,int size,const char *s,unsigned col){
    while(size>1&&width_chars(s)*size*6>width)size--;
    lettering(x,y,size,s,col);
}
static void morale_bar(int x,int y){
    char s[40];snprintf(s,sizeof s,"MORAL DA EQUIPE   %d/100",tour.morale);
    lettering(x,y,1,s,MILK);pane(x,y+15,188,8,INK);
    band(x,y+15,1+tour.morale*1.87f,8,0,.87f,tour.morale<45?FIRE:TEAL,tour.morale<45?GOLD:0xff2499ae);
}
static void newspaper(void){
    char s[105],t[28];
    const uint32_t paper=0xfff7eaca,ink=0xff212339,red=0xffad2924;
    band(0,0,640,480,0,.03f,0xff51433c,INK);
    band(20,14,600,402,0,.17f,paper,0xffe3d1ad);
    band(38,31,7,39,0,.25f,red,red);lettering(56,34,5,"GIRO MOTOR",ink);
    snprintf(s,sizeof s,"ANO %02d   /   EDIÇÃO %02d",tour.season,tour.round+1);
    lettering(434,37,1,s,red);lettering(434,56,1,"ESPORTES   /   BRASIL GT",ink);
    band(37,78,566,4,0,.25f,ink,ink);
    snprintf(s,sizeof s,"%s    /    %s",tracks[route],subtitle(route));
    lettering(40,94,1,s,red);
    if(!tour.round&&tour.rank>3)strcpy(s,"SELETIVA TERMINA SEM VAGA");
    else if(!tour.round)snprintf(s,sizeof s,"%s ASSINA COM %s",pilot_name(0),teams[tour.team]);
    else if(tour.round==16)snprintf(s,sizeof s,"%s CONQUISTA O BRASIL GT",pilot_name(ranked_pilot(1)));
    else if(tour.grid==1&&tour.rank==1)snprintf(s,sizeof s,"%s VENCE DE PONTA A PONTA",pilot_name(0));
    else snprintf(s,sizeof s,"%s VENCE EM %s",pilot_name(tour.winner),tracks[route]);
    line_fit(39,117,566,3,s,ink);
    band(37,151,566,1,0,.25f,ink,ink);
    portrait(profile.driver.face,40,168,137,1);
    lettering(41,317,1,pilot_name(0),ink);lettering(41,334,1,names[tour.last_model],red);
    format_time(t,sizeof t,tour.qualifying_time);
    snprintf(s,sizeof s,"%s LARGOU EM P%d",pilot_name(0),tour.grid);line_fit(196,173,398,2,s,ink);
    snprintf(s,sizeof s,"E CRUZOU A LINHA EM P%d.",tour.rank);lettering(196,198,2,s,ink);
    snprintf(s,sizeof s,"TEMPO DE CLASSIFICAÇÃO    %s",t);lettering(196,232,1,s,red);
    if(tour.round){
        snprintf(s,sizeof s,"LÍDER   %s    %d PTS",pilot_name(ranked_pilot(1)),tour.totals[ranked_pilot(1)]);
        line_fit(196,263,394,2,s,ink);
        snprintf(s,sizeof s,"SUA CAMPANHA    P%d    /    %d PTS    /    %d VITÓRIAS",stand_order(0),tour.totals[0],tour.wins);
        lettering(196,296,1,s,ink);
        snprintf(s,sizeof s,"PÓDIO    1  %s     2  %s     3  %s",pilot_name(tour.winner),pilot_name(tour.second),pilot_name(tour.third));
        lettering(196,323,1,s,red);
    }else{
        lettering(196,266,2,tour.rank<=3?"O PÓDIO ABRIU AS PORTAS.":"O PÓDIO FICOU PARA DEPOIS.",ink);
        if(tour.rank<=3)snprintf(s,sizeof s,"A EQUIPE CONFIRMOU O %s PARA A ESTREIA.",names[tour.car]);
        else strcpy(s,"UMA NOVA SELETIVA SERÁ DISPUTADA EM CURITIBA.");
        lettering(196,299,1,s,red);
    }
    band(38,359,564,2,0,.26f,ink,ink);
    snprintf(s,sizeof s,"VITÓRIA   /   %s",pilot_name(tour.winner));lettering(40,378,2,s,ink);
    lettering(435,383,1,"EDIÇÃO DE DOMINGO",red);
    footer(!tour.round&&tour.rank>3?"A  CONTINUAR      B  MENU":"A  SALA DE IMPRENSA      B  MENU");
}
static void qualify_results(void){
    char a[28],b[28],s[68];format_time(a,sizeof a,tour.first_lap);format_time(b,sizeof b,tour.qualifying_time);
    band(35,39,582,113,-14,.86f,INK,TILE);
    snprintf(s,sizeof s,"LARGADA EM P%d",tour.grid);center_label(57,3,s,GOLD);
    snprintf(s,sizeof s,"AQUECIMENTO  %s    /    VOLTA VÁLIDA  %s",a,b);
    center_label(100,1,s,SNOW);center_label(126,1,"A   VER GRID        B   MENU",TEAL);
}
static void paddock(void){
    char s[108],t[26];int page=tour.screen;
    if(page==REPORT){newspaper();return;}
    snprintf(s,sizeof s,"TEMPORADA %02d",tour.season);
    const char *title=page==MARKET?"CONTRATOS":page==GRID?"GRID DE LARGADA":page==RETRY?"NOVA CHANCE":
          page==SIGN?"PRIMEIRO CONTRATO":page==MEDIA||page==ANSWER?"COLETIVA":tour.round?"FIM DE SEMANA":"SELETIVA";
    backdrop(title,s);
    if(page==PREVIEW||page==GRID){
        pane(28,106,279,297,INK);
        if(tour.round)snprintf(s,sizeof s,"ETAPA %02d/16   /   %s",tour.round,cups[route/4]);
        else strcpy(s,"TESTE DE PILOTOS");
        mid(167,123,1,s,GOLD);place_title(167,151,route,3);route_map(168,274,1.65f);
        snprintf(s,sizeof s,"%d M    /    %d VOLTAS",(int)course_m,tour.round?track_laps():6);
        mid(167,362,1,s,TEAL);mid(167,381,1,save_note,ICE);
        if(page==GRID){
            for(int i=0;i<12;i++){
                int y=106+25*i,driver=0;
                if(i+1!=tour.grid)for(int j=0;j<11;j++)if(ai_seed(j)==i-(i+1>tour.grid))driver=j+1;
                format_time(t,sizeof t,driver?qual_target(driver-1):tour.qualifying_time);
                band(331,y,280,23,-4,.84f,!driver?GOLD:i%2?NIGHT:TILE,!driver?GOLD:INK);
                snprintf(s,sizeof s,"%02d  %s",i+1,pilot_name(driver));lettering(337,y+5,2,s,driver?SNOW:INK);
                lettering(515,y+8,1,t,driver?ICE:INK);
            }
            footer("A  CORRER                B  MENU");
        }else{
            lettering(332,119,2,names[selected],GOLD);
            lettering(332,148,1,tour.round?teams[tour.team]:"TRÊS VAGAS EM DISPUTA",SNOW);
            lettering(332,187,2,"CLASSIFICAÇÃO",TEAL);
            lettering(332,221,2,"1   AQUECIMENTO",SNOW);
            lettering(332,250,2,"2   VOLTA VÁLIDA",SNOW);
            if(!tour.round){
                lettering(332,303,1,"CONTRATO POR POSIÇÃO NA CORRIDA",GOLD);
                for(int i=0;i<3;i++){
                    snprintf(s,sizeof s,"P%d   %s",i+1,names[team_car[i]]);lettering(332,326+23*i,2,s,MILK);
                }
            }else{
                snprintf(s,sizeof s,"P%d   /   %d PONTOS",stand_order(0),tour.totals[0]);lettering(332,306,2,s,GOLD);
                snprintf(s,sizeof s,"META   P%d NA PROVA   /   P%d NO ANO",race_goal(),season_goal());
                lettering(332,332,1,s,ICE);morale_bar(332,360);
            }
            footer("A  CLASSIFICAR           B  MENU");
        }
    }else if(page==MEDIA||page==ANSWER){
        Interview const *q=interviews+tour.question;
        portrait(profile.driver.face,38,107,108,1);
        lettering(169,115,1,teams[tour.team],GOLD);lettering(169,139,2,pilot_name(0),SNOW);
        morale_bar(169,179);
        lettering(407,114,1,"GIRO MOTOR   /   AO VIVO",TEAL);
        snprintf(s,sizeof s,"%s    P%d",tracks[route],tour.rank);lettering(406,144,1,s,ICE);
        lettering(39,240,2,q->ask,MILK);
        if(page==MEDIA){
            for(int j=0;j<3;j++){
                int y=272+j*44;accent(47,y,554,37,j==career_cursor);
                lettering(57,y+11,2,q->option[j],career_cursor==j?INK:SNOW);
            }
            footer("CIMA BAIXO   RESPOSTA      A  CONFIRMAR");
        }else{
            pane(33,273,576,127,INK);lettering(49,292,2,q->option[tour.answer],SNOW);
            int d=tour.morale-tour.before;
            lettering(49,331,2,d>0?"A EQUIPE GOSTOU DA RESPOSTA.":d<0?"O BOX RECEBEU MAL A FALA.":"SEM MUDANÇA NO BOX.",d>0?TEAL:d<0?FIRE:ICE);
            snprintf(s,sizeof s,"MORAL    %d    /    %d",tour.before,tour.morale);lettering(49,371,1,s,GOLD);
            footer("A  CONTINUAR                B  MENU");
        }
    }else if(page==MARKET){
        int renewal=tour.offer_mask&(1<<tour.team);
        snprintf(s,sizeof s,"%s   /   %s",teams[tour.team],renewal?"RENOVAÇÃO OFERECIDA":"CONTRATO ENCERRADO");
        lettering(34,107,2,s,renewal?TEAL:FIRE);
        snprintf(s,sizeof s,"P%d   /   %d PTS    /    %d VITÓRIAS    /    %d POLES    /    MORAL %d",
                 stand_order(0),tour.totals[0],tour.wins,tour.poles,tour.morale);lettering(34,143,1,s,MILK);
        lettering(34,172,1,"PROPOSTAS PARA A PRÓXIMA TEMPORADA",ICE);
        for(int i=0,y=194;i<5;i++)if(tour.offer_mask&(1<<i)){
            accent(51,y,543,36,i==career_cursor);
            snprintf(s,sizeof s,"%s    /    %s",teams[i],names[team_car[i]]);
            lettering(63,y+12,2,s,career_cursor==i?INK:SNOW);
            lettering(493,y+14,1,i==tour.team?"RENOVAR":"NOVA EQUIPE",career_cursor==i?INK:TEAL);
            y+=42;
        }
        if(!tour.offer_mask){center_label(249,2,"SEM PROPOSTAS NESTA TEMPORADA",GOLD);center_label(294,2,"VOLTE À SELETIVA DE CURITIBA.",MILK);}
        footer(tour.offer_mask?"CIMA BAIXO  ESCOLHER       A  ASSINAR":"A  SELETIVA                 B  MENU");
    }else if(page==SIGN){
        pane(34,111,572,288,INK);portrait(profile.driver.face,51,132,156,1);
        lettering(231,145,1,"EQUIPE",ICE);lettering(231,170,3,teams[tour.team],GOLD);
        lettering(231,219,2,names[tour.car],SNOW);morale_bar(231,262);
        center_label(330,2,"CONTRATO DE UMA TEMPORADA",TEAL);
        snprintf(s,sizeof s,"16 ETAPAS    /    META  TOP %d    /    MORAL MÍNIMA  48",season_goal());
        center_label(366,1,s,ICE);
        footer("A  ESTREAR                  B  MENU");
    }else{
        place_title(320,149,CURITIBA,3);center_label(246,2,"TERMINE ENTRE OS TRÊS PRIMEIROS.",GOLD);
        center_label(297,2,"A SELETIVA SEGUE ABERTA.",MILK);
        footer("A  ESCOLHER CARRO           B  MENU");
    }
}
