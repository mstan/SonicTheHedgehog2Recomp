#include "sonic2_resources.h"
#include "sonic2_party.h"
#include "sonic2_mods.h"
#include "sonic2_campaign_file.h"
#include "recomp_launcher.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int delegated;
const RecompLauncherCModProvider *s2_sound_mods(const RecompLauncherCModProvider *base) { return base; }
static int playback, online;
int genesis_netplay_active(void) { return online; }
int genesis_replay_playing(void) { return playback; }
static int count(void *ctx) { assert(ctx == &delegated); return 1; }
static int enable(void *ctx, const char *p, const char *f, int on)
{ assert(ctx == &delegated && !strcmp(p,"base") && !strcmp(f,"wide") && on); ++delegated; return 1; }
static void slot_window_test(void)
{
    uint8_t *rom=calloc(1,0x100000),*ambiguous=calloc(1,0x100000);assert(rom && ambiguous);
    S2KnucklesArt art={0};uint8_t source[512],before[512],out[512],expected[512];
    for(unsigned i=0;i<512;++i)art.slot[i]=(uint8_t)(((i%15+1)<<4)|((i/4)%15+1));
    for(unsigned icon=0;icon<8;++icon)memset(rom+0x4EEFE + icon*512,(int)((icon+1)*17),512);
    for(unsigned s=0;s<3;++s)for(unsigned i=0;i<8;++i)rom[0x2C401+s*8+i]=(uint8_t)((i*3+s)&7);
    for(unsigned slot=0;slot<3;++slot)for(unsigned index=0;index<8;++index)for(unsigned offset=0;offset<32;++offset) {
        for(unsigned col=0;col<4;++col)for(unsigned row=0;row<32;++row) {
            unsigned entry=(index+(row+offset>=32))&7,icon=rom[0x2C401+slot*8+entry];
            unsigned at=col*128+((row+offset)&31)*4,dest=col*128+row*4;
            memcpy(source+dest,rom+0x4EEFE + icon*512+at,4);
            memcpy(expected+dest,icon?source+dest:art.slot+at,4);
        }
        memcpy(before,source,512);memset(out,0xA5,512);
        assert(s2_knuckles_slot_patterns(rom,0x100000,&art,slot,source,out));
        assert(!memcmp(out,expected,512) && !memcmp(source,before,512));
    }
    memset(source,0xFF,512);memset(out,0xA5,512);memcpy(before,out,512);
    assert(!s2_knuckles_slot_patterns(rom,0x100000,&art,0,source,out));
    assert(!memcmp(out,before,512));
    assert(!s2_knuckles_slot_patterns(rom,0xFFFFF,&art,0,source,out));
    assert(!s2_knuckles_slot_patterns(rom,0x100000,&art,3,source,out));
    /* Conflicting donor interpretations of identical native bytes are not
     * guessed. This also exercises a distinct immutable ROM identity. */
    memset(ambiguous+0x4EEFE,0x11,8*512);
    for(unsigned i=0;i<8;++i)ambiguous[0x2C401+i]=(uint8_t)i;
    memset(source,0x11,512);
    assert(!s2_knuckles_slot_patterns(ambiguous,0x100000,&art,0,source,out));
    assert(!memcmp(out,before,512));
    /* A syntactically empty stream cannot claim a complete native atlas. */
    rom[0x79BE0]=0xFF;memset(out,0xA5,512);
    uint8_t atlas[4096];memset(atlas,0xA5,sizeof atlas);
    assert(!s2_native_sprite_art_decode(rom,0x100000,S2_NATIVE_SIGNPOST,atlas,sizeof atlas));
    for(unsigned i=0;i<sizeof atlas;++i)assert(atlas[i]==0xA5);
    free(ambiguous);free(rom);
}
static void native_dez_window_decode_test(void)
{
    /* REV01 DEZWindow's complete bounded eight-tile stream. The output hash
     * is the original NemDec/VDP result, before another boss reclaims it. */
    static const uint8_t stream[]={
        0x00,0x08,0x80,0x43,0x03,0x74,0x08,0x85,0x03,0x00,0x86,0x05,0x18,0x87,0x24,0x0B,
        0x35,0x1B,0x88,0x03,0x01,0x74,0x0A,0x89,0x03,0x02,0x25,0x19,0x35,0x1C,0x8A,0x75,
        0x1D,0x8C,0x25,0x1A,0x8F,0x04,0x09,0x26,0x3E,0x75,0x1E,0xFF,0xFF,0xA8,0xBC,0x7E,
        0xA0,0x7E,0x1F,0xFB,0x20,0xA6,0x0A,0x60,0xA6,0x0A,0x60,0xA6,0x0A,0x60,0xA6,0x0A,
        0x60,0xA6,0x0A,0x60,0xA6,0x0A,0x63,0xFD,0x03,0xF3,0xB3,0xF8,0xA9,0xFC,0xE0,0xFC,
        0x6F,0xE7,0xFF,0x15,0xA1,0xF6,0x3F,0x39,0xEF,0xCF,0xFF,0x27,0x0A,0x7F,0x91,0x83,
        0x3F,0xC8,0xFC,0x39,0xF7,0xFD,0x6B,0xFF,0x31,0x11,0x11,0x11,0x11,0x11,0x15,0xF8,
        0xCF,0xB5,0xFB,0xFD,0x7E,0xFF,0x5E,0xFB,0xFF,0x35,0x5E,0xED,0x58,0xDE,0x67,0x9D,
        0xAB,0x1B,0xCC,0xF3,0xB5,0xB1,0x7C,0x9C,0xF6,0xB6,0x2F,0x93,0x90};
    uint8_t *rom=calloc(1,0x100000),out[258];assert(rom && sizeof stream==141);
    memcpy(rom+0x8EF96,stream,sizeof stream);memset(out,0xA5,sizeof out);
    assert(s2_native_sprite_art_decode(rom,0x100000,S2_NATIVE_DEZ_WINDOW,out,256)==256);
    uint32_t hash=2166136261u;for(unsigned i=0;i<256;++i)hash=(hash^out[i])*16777619u;
    assert(hash==0xE5E0F689u && out[256]==0xA5 && out[257]==0xA5);
    memset(out,0xA5,sizeof out);
    assert(!s2_native_sprite_art_decode(rom,0x100000,S2_NATIVE_DEZ_WINDOW,out,255));
    rom[0x8EF97]=9;
    assert(!s2_native_sprite_art_decode(rom,0x100000,S2_NATIVE_DEZ_WINDOW,out,256));
    for(unsigned i=0;i<sizeof out;++i)assert(out[i]==0xA5);
    free(rom);
}
static void amy_item_art_bounds_test(void)
{
    uint8_t *rom=calloc(1,0x200000);assert(rom);
    static const unsigned at[]={0x96002,0x98D78,0x968DA},tiles[]={12,12,78};
    for(unsigned n=0;n<3;++n) {
        uint8_t *p=rom+at[n];
        p[1]=(uint8_t)tiles[n];p[2]=(uint8_t)(0x81+n);
        p[3]=1;p[4]=0;p[5]=0x71;p[6]=1;p[7]=0xFF;
        /* One pixel, then eight-pixel runs. Native NemDec stops after
         * the declared tiles, leaving one final run pixel unused. */
        memset(p+8,0xFF,tiles[n]+1);p[8]=0x7F;
    }
    S2ItemArt art;memset(&art,0xA5,sizeof art);
    assert(s2_amy_item_art_decode(rom,0x200000,&art));
    for(unsigned i=0;i<sizeof art.life;++i)assert(art.life[i]==0x11);
    for(unsigned i=0;i<sizeof art.continue_icons;++i)assert(art.continue_icons[i]==0x22);
    assert(art.signpost_tiles==78);
    for(unsigned i=0;i<sizeof art.signpost;++i)assert(art.signpost[i]==0x33);
    S2ItemArt before=art;
    assert(!s2_amy_item_art_decode(rom,0x1FFFFF,&art));
    rom[0x96003]=11;assert(!s2_amy_item_art_decode(rom,0x200000,&art));rom[0x96003]=12;
    rom[0x98D79]=13;assert(!s2_amy_item_art_decode(rom,0x200000,&art));rom[0x98D79]=12;
    rom[0x968DB]=77;assert(!s2_amy_item_art_decode(rom,0x200000,&art));
    assert(!s2_amy_item_art_decode(NULL,0x200000,&art));
    assert(!s2_amy_item_art_decode(rom,0x200000,NULL));
    assert(!memcmp(&art,&before,sizeof art));free(rom);
}
int main(int argc, char **argv)
{
    native_dez_window_decode_test();
    slot_window_test();
    amy_item_art_bounds_test();
    assert(argc == 2 || argc == 3 || argc == 4 || argc == 5);
    s2_party_load(argv[1]); s2_resources_load(argv[1]);
    s2_campaign_file_load(argv[1]);
    assert(s2_party.amy_enabled && !s2_party.s3k_enabled && !s2_party.save_menu_enabled);
    RecompLauncherCModProvider base = {0}; base.ctx=&delegated; base.package_count=count; base.feature_count=count; base.feature_enable=enable;
    const RecompLauncherCModProvider *p=s2_mods(&base);
    assert(p->package_count(p->ctx)==7 && p->feature_count(p->ctx)==12);
    RecompLauncherCModFeature split;
    assert(p->feature_get(p->ctx,10,&split) && !split.enabled && !strcmp(split.id,"split-screen"));
    assert(p->set_enabled(p->ctx,"sonic2.local-coop",1) && s2_party.local_split_screen);
    assert(p->feature_enable(p->ctx,"sonic2.local-coop","split-screen",0) && !s2_party.local_split_screen);
    RecompLauncherCModOption presentation;
    assert(p->feature_option_get(p->ctx,"sonic2.presentation","presentation",0,&presentation));
    assert(!strcmp(presentation.value,"original")&&!s2_party.presentation_enabled);
    assert(p->feature_set_option(p->ctx,"sonic2.presentation","presentation","save-entry","special-stage"));
    assert(s2_party.presentation_enabled&&s2_party.save_entry_warp);
    assert(!p->feature_set_option(p->ctx,"sonic2.presentation","presentation","save-entry","unknown"));
    assert(p->feature_enable(p->ctx,"sonic2.presentation","presentation",0));
    assert(!s2_party.presentation_enabled&&s2_party.save_entry_warp);
    assert(p->feature_enable(p->ctx,"sonic2.s3k","knuckles-flow",1)&&s2_party.knuckles_flow);
    assert(p->feature_enable(p->ctx,"sonic2.s3k","knuckles-flow",0)&&!s2_party.knuckles_flow);
    assert(!s2_party.infinite_lives && !s2_party.infinite_time && !s2_party.easy_debug);
    assert(p->feature_get(p->ctx,7,&(RecompLauncherCModFeature){0}));
    assert(p->feature_enable(p->ctx,"sonic2.practice","easy-debug",1) && s2_party.easy_debug);
    assert(p->feature_enable(p->ctx,"sonic2.practice","easy-debug",0) && !s2_party.easy_debug);
    assert(p->feature_get(p->ctx,5,&(RecompLauncherCModFeature){0}));
    assert(p->feature_enable(p->ctx,"sonic2.practice","infinite-lives",1));
    assert(s2_party.infinite_lives && !s2_party.infinite_time);
    assert(p->feature_resource_count(p->ctx,"sonic2.practice","infinite-lives")==0);
    assert(p->set_enabled(p->ctx,"sonic2.practice",1) && s2_party.infinite_time && s2_party.easy_debug);
    assert(p->set_enabled(p->ctx,"sonic2.practice",0) && !s2_party.infinite_lives && !s2_party.infinite_time && !s2_party.easy_debug);
    online=1;
    assert(!p->feature_enable(p->ctx,"sonic2.practice","infinite-lives",1) && !s2_party.infinite_lives);
    assert(p->feature_enable(p->ctx,"sonic2.practice","infinite-lives",0));
    online=0;
    assert(p->feature_enable(p->ctx,"base","wide",1) && delegated==1);
    assert(!p->feature_enable(p->ctx,"sonic2.s3k","knuckles",1));
    assert(!s2_party.s3k_enabled && *p->last_error(p->ctx));
    assert(!p->feature_enable(p->ctx,"sonic2.s3k","save-menu",1));
    assert(!p->feature_enable(p->ctx,"sonic2.s3k","unknown-feature",1));
    assert(delegated==1 && !s2_party.save_menu_enabled);
    assert(!s2_resource_set(2,"missing") && !s2_resource_set(0,"missing"));
    RecompLauncherCModFeature f;
    assert(p->feature_get(p->ctx,0,&f) && f.enabled && !strcmp(f.id,"amy"));
    assert(p->feature_get(p->ctx,1,&f) && !f.enabled && !strcmp(f.package_name,"S3&K"));
    assert(p->feature_get(p->ctx,2,&f) && !f.enabled && !strcmp(f.id,"save-menu"));
    assert(p->feature_get(p->ctx,3,&f) && !f.enabled && !strcmp(f.id,"mighty"));
    assert(p->feature_get(p->ctx,4,&f) && f.enabled && !strcmp(f.id,"shadow"));
    assert(!p->feature_enable(p->ctx,"sonic2.megamix","mighty",1));
    assert(!p->set_enabled(p->ctx,"sonic2.megamix",1));
    assert(!p->feature_enable(p->ctx,"sonic2.megamix","shadow",1));
    playback=1;
    assert(p->feature_enable(p->ctx,"sonic2.megamix","shadow",1));
    playback=0;
    assert(!p->feature_enable(p->ctx,"sonic2.megamix","save-menu",1));
    assert(p->feature_resource_count(p->ctx,"sonic2.s3k","knuckles")==2);
    assert(p->feature_resource_count(p->ctx,"sonic2.s3k","save-menu")==2);
    RecompLauncherCModResource resource;
    assert(p->feature_resource_get(p->ctx,"sonic2.s3k","save-menu",1,&resource));
    assert(!strcmp(resource.id,"campaign-sram") && !resource.required && !resource.path[0]);
    assert(p->feature_resource_get(p->ctx,"sonic2.s3k","knuckles",1,&resource));
    assert(!strcmp(resource.id,"original-knuckles-art") && !resource.required && !resource.verified);
    assert(strstr(resource.file_patterns,"*.gen") && strstr(resource.file_patterns,"*.68k"));
    assert(p->feature_resource_get(p->ctx,"sonic2.s3k","save-menu",0,&resource));
    assert(strstr(resource.file_patterns,"*.gen") && strstr(resource.file_patterns,"*.68k"));
    assert(strstr(resource.description,"combined Sonic 3 & Knuckles"));
    assert(p->feature_resource_get(p->ctx,"sonic2.s3k","knuckles",1,&resource));
    assert(!p->feature_resource_set_path(p->ctx,"sonic2.s3k","knuckles",resource.id,"missing-kis2.bin"));
    assert(!s2_resource_knuckles_art() && !s2_party.kis2_path[0]);
    assert(!s2_resource_amy_special());
    assert(!p->feature_resource_set_path(p->ctx,"sonic2.s3k","save-menu","campaign-sram","missing-campaign.srm"));
    assert(*p->last_error(p->ctx) && !s2_party.campaign_path[0]);
    assert(p->feature_resource_set_path(p->ctx,"sonic2.s3k","save-menu","campaign-sram",""));
    if ((argc==4 || argc==5) && !strcmp(argv[2],"s3k-only")) {
        assert(p->feature_resource_set_path(p->ctx,"sonic2.s3k","save-menu","owner-rom",argv[3]));
        assert(s2_resource_owner_verified(S2_RESOURCE_SK));
        const S2SaveAssets *menu=s2_resource_save_assets();
        assert(menu && menu->finish_ready);
        assert(p->feature_enable(p->ctx,"sonic2.s3k","save-menu",1));
        assert(s2_party.save_menu_enabled);
        if (argc==5) {
            assert(!p->feature_resource_set_path(p->ctx,"sonic2.s3k","save-menu","owner-rom",argv[4]));
            assert(strstr(p->last_error(p->ctx),".gen"));
            assert(s2_resource_owner_verified(S2_RESOURCE_SK) && s2_resource_save_assets()==menu);
        }
    } else if (argc==3) {
        assert(p->feature_resource_set_path(p->ctx,"sonic2.s3k","knuckles","original-knuckles-art",argv[2]));
        const S2KnucklesEnding *ending=s2_resource_knuckles_ending();
        assert(ending && ending->tile_bytes && ending->tile_bytes<=sizeof ending->tiles);
        FILE *original=fopen(argv[2],"rb");assert(original);
        uint8_t source_art[0x970],source_palette[128];
        assert(!fseek(original,0xDEA00,SEEK_SET) && fread(source_art,1,sizeof source_art,original)==sizeof source_art);
        assert(!fseek(original,0x3090BC,SEEK_SET) && fread(source_palette,1,sizeof source_palette,original)==sizeof source_palette);
        unsigned tile_count=((unsigned)source_art[0]<<8|source_art[1])&0x7FFFu;
        assert(ending->tile_bytes==tile_count*32u);
        unsigned ink=0;
        for(size_t i=0;i<ending->tile_bytes;++i)ink+=ending->tiles[i]!=0;
        assert(ink>100 && !memcmp(source_palette,ending->palette,sizeof source_palette));
        uint8_t source_super[66];
        assert(!fseek(original,0x301EE0,SEEK_SET) && fread(source_super,1,sizeof source_super,original)==sizeof source_super);
        assert(!memcmp(source_super,ending->super_palette,sizeof source_super));
        uint8_t maps[0x400];assert(!fseek(original,0x3091E0,SEEK_SET) && fread(maps,1,sizeof maps,original)==sizeof maps);
        for(unsigned n=0;n<S2_ENDING_FRAMES;++n) {
            unsigned src=(unsigned)maps[n*2]<<8|maps[n*2+1];
            unsigned pieces=(unsigned)maps[src]<<8|maps[src+1];
            const S2EndingFrame *frame=&ending->frames[n];
            assert(src+2+pieces*6<=sizeof maps && pieces==frame->count);
            uint8_t sat[S2_ENDING_PIECES*8];
            assert(s2_ending_draw_sat(frame,sat,4,0x8019,3,128,128)==pieces);
            for(unsigned i=0;i<pieces;++i) {
                const uint8_t *s=maps+src+2+i*6,*d=sat+i*8;
                const S2EndingPiece *piece=&frame->pieces[i];
                assert(piece->size==(s[1]&15u) && piece->y==(int8_t)s[0]);
                assert(piece->attr==((unsigned)s[2]<<8|s[3]) && piece->x==(int16_t)((unsigned)s[4]<<8|s[5]));
                unsigned x=(128-piece->x-8*((s[1]>>2&3)+1))&511u;
                unsigned y=(128-piece->y-8*((s[1]&3)+1))&65535u;
                unsigned attr=((piece->attr+0x8019)^0x1800)&65535u;
                assert(d[0]==(y>>8) && d[1]==(y&255u) && d[2]==piece->size && d[3]==5+i);
                assert(d[4]==(attr>>8) && d[5]==(attr&255u) && ((unsigned)d[6]<<8|d[7])==(x?x:1));
            }
        }
        fclose(original);
        const S2KnucklesArt *art=s2_resource_knuckles_art();
        assert(art && art->palette[4]==0x080 && art->palette[6]==0xEEE);
        for(unsigned frame=0;frame<S2_SPECIAL_FRAMES;++frame) {
            const S2SpecialArtFrame *special=&art->special[frame];
            assert(special->count>=2 && special->count<=S2_SPECIAL_PIECES);
            unsigned ink=0;
            for(unsigned i=0;i<sizeof special->tiles;++i)ink+=special->tiles[i]!=0;
            assert(ink>200);
        }
        for(unsigned frame=0;frame<S2_SS_RESULT_FRAMES;++frame)
            assert(art->special_results[frame].count>0 && art->special_results[frame].count<=S2_SS_RESULT_PIECES);
        assert((art->special_results[29].pieces[0].attr&2047)==0x3E);
        S2KnucklesArt before=*art;
        assert(!s2_resource_set(S2_RESOURCE_KIS2,"missing-kis2.bin"));
        assert(!memcmp(&before,s2_resource_knuckles_art(),sizeof before));
        assert(!strcmp(s2_party.kis2_path,argv[2]));
        assert(p->feature_resource_get(p->ctx,"sonic2.s3k","knuckles",1,&resource) && resource.verified);
        assert(p->feature_resource_set_path(p->ctx,"sonic2.s3k","knuckles",resource.id,""));
        assert(!s2_resource_knuckles_art() && !s2_party.kis2_path[0]);
    } else if (argc==4) {
        assert(s2_resource_set(S2_RESOURCE_AMY,argv[2]));
        assert(s2_resource_set(S2_RESOURCE_SK,argv[3]));
        assert(s2_resource_bank(S2_RESOURCE_AMY)->count==253);
        assert(s2_resource_bank(S2_RESOURCE_AMY)->animation_count==44);
        const S2SpecialStageArt *special=s2_resource_amy_special();
        const S2ItemArt *items=s2_resource_amy_items();assert(items);
        S2ItemArt items_before=*items;
        assert(special && special->frames[11].count==6 && special->palette[2]==0x00C);
        for(unsigned frame=0;frame<S2_SPECIAL_FRAMES;++frame)
            assert(special->frames[frame].count>=3 && special->frames[frame].count<=6);
        assert(special->results[1].count==7 && special->results[13].count==5 && !special->results[29].count);
        assert(special->results[1].pieces[6].x==-24 && special->results[1].pieces[6].attr==0x5D8);
        S2SpecialStageArt special_before;memcpy(&special_before,special,sizeof special_before);
        uint8_t *rom=malloc(0x200000);assert(rom);FILE *donor=fopen(argv[2],"rb");assert(donor);
        assert(fread(rom,1,0x200000,donor)==0x200000);fclose(donor);
        S2SpecialStageArt unchanged;memcpy(&unchanged,special,sizeof unchanged);
        assert(!s2_amy_special_ui_decode(rom,0x1FFFFF,&unchanged));
        unsigned mp=0x15262+((unsigned)rom[0x15264]<<8|rom[0x15265]);
        uint8_t count=rom[mp];rom[mp]=1;
        assert(!s2_amy_special_ui_decode(rom,0x200000,&unchanged));rom[mp]=count;
        uint8_t header=rom[0x9BDEB];rom[0x9BDEB]=1;
        assert(!s2_amy_special_ui_decode(rom,0x200000,&unchanged));rom[0x9BDEB]=header;
        assert(!memcmp(&unchanged,special,sizeof unchanged));free(rom);
        assert(s2_resource_bank(S2_RESOURCE_SK)->count==251);
        assert(s2_resource_bank(S2_RESOURCE_SK)->animation_count==37);
        assert(s2_resource_owner_verified(S2_RESOURCE_SK) && s2_resource_save_assets());
        const S2SaveAssets *menu=s2_resource_save_assets();
        assert(menu->finish_ready);
        /* The stream contains three full DMA blocks and $380 bytes of the
         * fourth; native loc_C7CC copies the preceding portrait's tail. */
        unsigned super_tails_ink=0;
        for(unsigned i=0;i<0x380;++i)super_tails_ink+=menu->finish_tiles[3][i]!=0;
        assert(super_tails_ink>0);
        assert(!memcmp(menu->finish_tiles[3]+0x380,menu->finish_tiles[2]+0x380,0x540));
        assert(memcmp(menu->finish_palette[2],menu->finish_palette[4],sizeof menu->finish_palette[2]));
        assert(memcmp(menu->finish_palette[3],menu->finish_palette[5],sizeof menu->finish_palette[3]));
        assert(!s2_resource_set(S2_RESOURCE_SK,argv[2]));
        assert(s2_resource_save_assets()==menu && s2_resource_owner_verified(S2_RESOURCE_SK));
        const S2DonorBank *before=s2_resource_bank(S2_RESOURCE_AMY);
        uint8_t *pixels=before->frames[1].pixels;
        assert(!s2_resource_set(S2_RESOURCE_AMY,argv[3]));
        assert(s2_resource_verified(S2_RESOURCE_AMY) && before->frames[1].pixels==pixels);
        assert(!memcmp(&special_before,s2_resource_amy_special(),sizeof special_before));
        assert(!memcmp(&items_before,s2_resource_amy_items(),sizeof items_before));
        assert(!strcmp(s2_party.amy_path,argv[2]));
        assert(p->feature_enable(p->ctx,"sonic2.s3k","knuckles",1));
        assert(s2_party.s3k_enabled);
        assert(!strcmp(s2_party.roster.character[0],"sonic"));
        assert(!strcmp(s2_party.roster.character[1],"tails"));
        assert(p->commit_netplay(p->ctx,"unused") && s2_party.s3k_enabled);
        assert(p->feature_enable(p->ctx,"sonic2.s3k","knuckles",0));
        assert(p->feature_enable(p->ctx,"sonic2.s3k","save-menu",1));
        assert(s2_party.save_menu_enabled && !s2_party.s3k_enabled);
        assert(!p->commit_netplay(p->ctx,"unused") && *p->last_error(p->ctx));
        assert(p->feature_get(p->ctx,1,&f) && !f.enabled);
        assert(p->feature_get(p->ctx,2,&f) && f.enabled);
        assert(p->feature_resource_count(p->ctx,"sonic2.s3k","save-menu")==2);
        assert(p->feature_enable(p->ctx,"sonic2.s3k","save-menu",0));
        assert(p->set_enabled(p->ctx,"sonic2.s3k",1));
        assert(s2_party.s3k_enabled && s2_party.save_menu_enabled);
        assert(p->set_enabled(p->ctx,"sonic2.s3k",0));
        assert(!s2_party.s3k_enabled && !s2_party.save_menu_enabled);
    }
    s2_resources_shutdown();
    assert(!s2_resource_verified(0) && !s2_resource_verified(1));
    assert(!s2_resource_owner_verified(1) && !s2_resource_save_assets());
    assert(!s2_resource_amy_special());
    assert(!s2_resource_amy_items());
    puts("Owner-resource identity, atomic replacement and composed Mods provider passed");
    return 0;
}
