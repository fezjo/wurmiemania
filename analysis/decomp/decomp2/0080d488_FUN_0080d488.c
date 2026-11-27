// 0080d488 FUN_0080d488 size=715

void FUN_0080d488(void)

{
  LCID LVar1;
  uint uVar2;
  int iVar3;
  int extraout_ECX;
  int extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  int extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  int extraout_ECX_06;
  int extraout_ECX_07;
  int extraout_ECX_08;
  undefined4 extraout_ECX_09;
  byte *unaff_EBX;
  undefined4 *in_FS_OFFSET;
  byte *local_44;
  byte *local_40;
  byte *local_3c;
  char *local_38;
  undefined4 *local_34;
  undefined4 *local_30;
  undefined4 *local_2c;
  undefined4 *local_28;
  undefined4 local_24;
  byte *pbVar4;
  byte *local_1c;
  byte *local_18;
  undefined4 *local_14;
  undefined4 *local_c;
  undefined4 *local_8;
  
  local_14 = (undefined4 *)((int)register0x00000010 + -4);
  iVar3 = 8;
  do {
    local_8 = (undefined4 *)0x0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  local_18 = &LAB_0080d753;
  local_1c = (byte *)*in_FS_OFFSET;
  *in_FS_OFFSET = &local_1c;
  FUN_0080d314();
  FUN_0080bc7c();
  if (DAT_008c574c != '\0') {
    FUN_0080be54();
  }
  LVar1 = GetThreadLocale();
  local_24 = (undefined4 *)0x80d4d7;
  FUN_0080bbcc(LVar1,0x14,(undefined4 *)0x0,(int *)&local_14);
  FUN_00804988(&DAT_008c5680,local_14);
  local_24 = (undefined4 *)0x80d4f9;
  FUN_0080bbcc(LVar1,0x1b,(undefined4 *)&DAT_0080d768,(int *)&local_18);
  uVar2 = FUN_00808d80(local_18,0,extraout_ECX);
  DAT_008c5684 = (undefined1)uVar2;
  local_24 = (undefined4 *)0x80d51d;
  FUN_0080bbcc(LVar1,0x1c,(undefined4 *)&DAT_0080d768,(int *)&local_1c);
  uVar2 = FUN_00808d80(local_1c,0,extraout_ECX_00);
  DAT_008c5685 = (undefined1)uVar2;
  uVar2 = FUN_0080bc18(LVar1,0xf,CONCAT31((int3)((uint)extraout_ECX_01 >> 8),0x2c));
  DAT_008c5686 = (undefined1)uVar2;
  uVar2 = FUN_0080bc18(LVar1,0xe,CONCAT31((int3)((uint)extraout_ECX_02 >> 8),0x2e));
  DAT_008c5687 = (undefined1)uVar2;
  pbVar4 = (byte *)((int)register0x00000010 + -0x20);
  local_24 = (undefined4 *)0x80d567;
  FUN_0080bbcc(LVar1,0x19,(undefined4 *)&DAT_0080d768,(int *)pbVar4);
  uVar2 = FUN_00808d80(pbVar4,0,extraout_ECX_03);
  DAT_008c5688 = (undefined1)uVar2;
  uVar2 = FUN_0080bc18(LVar1,0x1d,CONCAT31((int3)((uint)extraout_ECX_04 >> 8),0x2f));
  DAT_008c5689 = (undefined1)uVar2;
  local_24 = (undefined4 *)0x80d59e;
  FUN_0080bbcc(LVar1,0x1f,(undefined4 *)"m/d/yy",(int *)&local_28);
  FUN_0080bf04(local_28,&local_24);
  FUN_00804988(&DAT_008c568c,local_24);
  local_24 = (undefined4 *)0x80d5cb;
  FUN_0080bbcc(LVar1,0x20,(undefined4 *)"mmmm d, yyyy",(int *)&local_30);
  FUN_0080bf04(local_30,(int *)&local_2c);
  FUN_00804988(&DAT_008c5690,local_2c);
  uVar2 = FUN_0080bc18(LVar1,0x1e,CONCAT31((int3)((uint)extraout_ECX_05 >> 8),0x3a));
  DAT_008c5694 = (undefined1)uVar2;
  local_24 = (undefined4 *)0x80d60b;
  FUN_0080bbcc(LVar1,0x28,(undefined4 *)&DAT_0080d79c,(int *)&local_34);
  FUN_00804988(&DAT_008c5698,local_34);
  local_24 = (undefined4 *)0x80d62d;
  FUN_0080bbcc(LVar1,0x29,(undefined4 *)&DAT_0080d7a8,(int *)&local_38);
  FUN_00804988(&DAT_008c569c,(undefined4 *)local_38);
  FUN_00804934((int *)&local_c);
  FUN_00804934((int *)((int)register0x00000010 + -0x10));
  local_24 = (undefined4 *)0x80d65f;
  FUN_0080bbcc(LVar1,0x25,(undefined4 *)&DAT_0080d768,(int *)&local_3c);
  uVar2 = FUN_00808d80(local_3c,0,extraout_ECX_06);
  if (uVar2 == 0) {
    FUN_008049cc((int *)&local_8,0x80d7b4);
  }
  else {
    FUN_008049cc((int *)&local_8,0x80d7c0);
  }
  local_24 = (undefined4 *)0x80d69e;
  FUN_0080bbcc(LVar1,0x23,(undefined4 *)&DAT_0080d768,(int *)&local_40);
  uVar2 = FUN_00808d80(local_40,0,extraout_ECX_07);
  if (uVar2 == 0) {
    local_24 = (undefined4 *)0x80d6c1;
    FUN_0080bbcc(LVar1,0x1005,(undefined4 *)&DAT_0080d768,(int *)&local_44);
    uVar2 = FUN_00808d80(local_44,0,extraout_ECX_08);
    if (uVar2 == 0) {
      FUN_008049cc((int *)((int)register0x00000010 + -0x10),0x80d7cc);
    }
    else {
      FUN_008049cc((int *)&local_c,0x80d7dc);
    }
  }
  local_24 = local_8;
  local_28 = (undefined4 *)&DAT_0080d7ec;
  local_30 = (undefined4 *)0x80d708;
  FUN_00804cb4(&DAT_008c56a0,4);
  local_30 = local_c;
  local_34 = local_8;
  local_38 = ":mm:ss";
  local_40 = (byte *)0x80d725;
  local_3c = unaff_EBX;
  FUN_00804cb4(&DAT_008c56a4,4);
  local_40 = (byte *)0x80d733;
  uVar2 = FUN_0080bc18(LVar1,0xc,CONCAT31((int3)((uint)extraout_ECX_09 >> 8),0x2c));
  DAT_008c574e = (undefined1)uVar2;
  *in_FS_OFFSET = local_3c;
  local_34 = (undefined4 *)&LAB_0080d75a;
  local_38 = (char *)0x80d752;
  FUN_00804958((int *)&local_44,0x10);
  return;
}

