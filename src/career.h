/* One persistent 16-round career, independent of cup medals. Stage zero is
   a stand-alone trial in Curitiba. Never index the 16 ghost slots with it. */
enum { TRYOUT, PREVIEW, GRID, REPORT, MEDIA, ANSWER, SIGN, MARKET, RETRY };
typedef struct {
    uint16_t totals[12];
    uint16_t season, qualifying_time, first_lap;
    uint8_t round, screen, strength, car, team, morale, grid, rank;
    uint8_t winner, wins, poles, answer, before, offer_mask, question, last_model, second, third;
} Career;
static const uint8_t calendar[17]={CURITIBA,13,11,6,2,8,14,0,4,9,15,5,1,10,7,12,3};
static const char *const drivers[11]={"L. PIRES","ANA LUZ","R. CAMPOS","ISA MOTA","N. LIMA",
    "BIA PRADO","G. LIRA","SOFIA REIS","C. ALVES","LARA LEAL","J. ASSIS"};
static const char *const teams[]={"SERRA MOTOR","VÉRTICE","PAMPA RACING","MARÉ ALTA","GRALHA AZUL"};
static const int team_car[]={0,4,2,1,4};
static int career_cursor,playing_qualifier;
static int qualifying(void){return race_mode==CAREER && playing_qualifier;}
static int valid_career(const Career *a){
    if(a->screen==TRYOUT)return a->round==0;
    if(a->screen>RETRY||a->strength>HARD||a->round>16||a->morale>100||
       a->car>=CARS||a->team>=5||a->answer>2||a->question>=8||a->grid>12||
       a->rank>12||a->second>11||a->third>11||a->winner>11||a->offer_mask>=32||a->last_model>=CARS)return 0;
    if(!a->season||a->car>4||a->last_model>4||a->car==3)return 0;
    if(a->screen==GRID&&(!a->grid||!a->qualifying_time))return 0;
    if(a->screen>=REPORT&&!a->rank)return 0;
    return 1;
}
