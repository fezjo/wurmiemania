// 0080be54 FUN_0080be54 size=151

void FUN_0080be54(void)

{
  LCID LVar1;
  uint Calendar;
  undefined4 *puVar2;
  int extraout_ECX;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  uint Calendar_00;
  int *piVar4;
  CALTYPE CVar5;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (byte *)0x0;
  puStack_14 = &LAB_0080beeb;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  piVar4 = &local_8;
  LVar1 = GetThreadLocale();
  FUN_0080bbcc(LVar1,0x100b,(undefined4 *)&DAT_0080bf00,piVar4);
  Calendar = FUN_00808d80(local_8,1,extraout_ECX);
  if (Calendar - 3 < 3) {
    CVar5 = 4;
    Calendar_00 = Calendar;
    LVar1 = GetThreadLocale();
    EnumCalendarInfoA(FUN_0080bda0,LVar1,Calendar_00,CVar5);
    iVar3 = 7;
    puVar2 = &DAT_008c576c;
    do {
      *puVar2 = 0xffffffff;
      puVar2 = puVar2 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    CVar5 = 3;
    LVar1 = GetThreadLocale();
    EnumCalendarInfoA(FUN_0080bddc,LVar1,Calendar,CVar5);
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0080bef2;
  puStack_14 = (undefined1 *)0x80beea;
  FUN_00804934(&local_8);
  return;
}

