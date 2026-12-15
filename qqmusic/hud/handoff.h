// Only retry when the on-foot source actually played and the car took over.
// Driven on the same worker as radio.log and the lyric clock, never in draw().
typedef struct {
    ULONGLONG speakerAt, heardAt, due;
    int manual, car, active, armed;
} Transfer;
static Transfer hand;
static void transfer_event(const char *s,ULONGLONG now){
    if(!strcmp(s,"custom-radio: session started")){
        hand=(Transfer){0};return;
    }
    if(!strcmp(s,"custom-radio: paused")){
        hand.manual=1;hand.armed=0;hand.due=0;return;
    }
    if(!strcmp(s,"custom-radio: playing"))hand.manual=0;
    if(strstr(s,"custom-radio: [")==s&&!qq){hand=(Transfer){0};return;}
    if(strstr(s,"radio HUD: speaker enter")==s){
        hand.speakerAt=now;hand.car=0;hand.due=0;
    }
    if(strstr(s,"custom-radio: game radio station ")==s){
        hand.car=1;hand.speakerAt=0;hand.active=0;
        if(!station)hand.due=0;
    }
    if(!strcmp(s,"custom-radio: car radio off")){
        hand.car=1;hand.speakerAt=0;hand.active=0;hand.due=0;
    }
    if(!strcmp(s,"custom-radio: car radio on")){
        hand.car=1;hand.speakerAt=0;hand.active=0;
    }
    if(strstr(s,"custom-radio: game paused")==s)hand.due=0;
    if(hand.car&&hand.armed&&station&&radioOn&&qq&&!hand.manual&&
       (!strcmp(s,"custom-radio: car radio on")||strstr(s,"custom-radio: game radio station ")==s)){
        if(now-hand.heardAt<120000)hand.due=now+650;
        hand.armed=0;
    }
}
static int transfer_step(ULONGLONG now,int paused,int isPlaying,int foreground){
    if(!qq||hand.manual){hand.armed=0;hand.due=0;return 0;}
    if(paused){hand.due=0;return 0;}
    if(!hand.car&&personalRadio&&isPlaying==1&&
       (hand.active||(hand.speakerAt&&now-hand.speakerAt<10000))){
        hand.active=hand.armed=1;hand.heardAt=now;
    }
    if(!hand.due)return 0;
    if(!radioOn||!station||now>hand.due+1500){hand.due=0;return 0;}
    if(now<hand.due||!foreground)return 0;
    hand.due=0;
    return 1;
}
