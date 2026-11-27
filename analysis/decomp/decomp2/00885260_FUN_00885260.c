// 00885260 FUN_00885260 size=331

void FUN_00885260(int param_1)

{
  BOOL BVar1;
  DWORD DVar2;
  int *piVar3;
  int iVar4;
  char *pcVar5;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
  DWORD *pDVar7;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  uint *local_24;
  byte *local_20;
  int local_1c;
  DWORD local_18;
  undefined1 local_14;
  int local_10;
  undefined1 local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = (uint *)0x0;
  local_8 = (undefined4 *)0x0;
  local_1c = 0;
  local_20 = (byte *)0x0;
  puStack_34 = &LAB_008853ab;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  BVar1 = wglMakeCurrent(*(HDC *)(param_1 + 0x44),*(HGLRC *)(param_1 + 0x40));
  if (BVar1 == 0) {
    piVar3 = &local_8;
    local_18 = GetLastError();
    local_14 = 0;
    DVar2 = GetLastError();
    FUN_0080bb80(DVar2,&local_1c);
    local_10 = local_1c;
    local_c = 0xb;
    pDVar7 = &local_18;
    FUN_00806798(&PTR_DAT_00883fc0,(int *)&local_20);
    FUN_008099e0(local_20,pDVar7,1,piVar3);
    piVar3 = FUN_0080c3ac((int *)PTR_DAT_0086d724,'\x01',local_8);
    FUN_00804350((int)piVar3);
  }
  iVar4 = GetPixelFormat(*(HDC *)(param_1 + 0x44));
  uVar6 = iVar4 == DAT_008c8760;
  if (!(bool)uVar6) {
    pcVar5 = (char *)glGetString();
    FUN_00804b2c((int *)&local_24,pcVar5);
    FUN_00804d40(local_24,DAT_008c8764);
    if ((bool)uVar6) {
      FUN_00865658();
      FUN_00866d2c();
    }
    else {
      FUN_008620dc();
      FUN_00865ab0();
      pcVar5 = (char *)glGetString();
      FUN_00804b2c((int *)&DAT_008c8764,pcVar5);
    }
    DAT_008c8760 = iVar4;
  }
  if ((((*(char *)(param_1 + 0x1c) == '\x03') || (*(char *)(param_1 + 0x1c) == '\x05')) &&
      (*PTR_DAT_008c3d68 != '\0')) && (*PTR_DAT_008c3be0 != '\0')) {
    glHint();
  }
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_008853b2;
  puStack_34 = (undefined1 *)0x8853a2;
  FUN_00804958((int *)&local_24,3);
  puStack_34 = (undefined1 *)0x8853aa;
  FUN_00804934(&local_8);
  return;
}

