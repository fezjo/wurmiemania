// 0080bc7c FUN_0080bc7c size=275

void FUN_0080bc7c(void)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 *local_1c;
  undefined4 *local_18;
  undefined4 *local_14;
  undefined4 *local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = 0;
  local_10 = (undefined4 *)0x0;
  local_14 = (undefined4 *)0x0;
  local_18 = (undefined4 *)0x0;
  local_1c = (undefined4 *)0x0;
  puStack_30 = &LAB_0080bd8f;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  local_8 = GetThreadLocale();
  iVar1 = 1;
  piVar2 = (int *)&DAT_008c56a8;
  piVar3 = (int *)&DAT_008c56d8;
  do {
    FUN_0080bc40(iVar1 + 0x43,iVar1 + -1,0x8c21b8,(int *)&local_10,0xb,(int)register0x00000010 + -4)
    ;
    FUN_00804988(piVar2,local_10);
    FUN_0080bc40(iVar1 + 0x37,iVar1 + -1,0x8c21e8,(int *)&local_14,0xb,(int)register0x00000010 + -4)
    ;
    FUN_00804988(piVar3,local_14);
    iVar1 = iVar1 + 1;
    piVar3 = piVar3 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar1 != 0xd);
  iVar1 = 1;
  piVar2 = (int *)&DAT_008c5708;
  piVar3 = (int *)&DAT_008c5724;
  do {
    local_c = (iVar1 + 5) % 7;
    FUN_0080bc40(local_c + 0x31,iVar1 + -1,0x8c2218,(int *)&local_18,6,(int)register0x00000010 + -4)
    ;
    FUN_00804988(piVar2,local_18);
    FUN_0080bc40(local_c + 0x2a,iVar1 + -1,0x8c2234,(int *)&local_1c,6,(int)register0x00000010 + -4)
    ;
    FUN_00804988(piVar3,local_1c);
    iVar1 = iVar1 + 1;
    piVar3 = piVar3 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar1 != 8);
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_0080bd96;
  puStack_30 = (undefined1 *)0x80bd8e;
  FUN_00804958((int *)&local_1c,4);
  return;
}

