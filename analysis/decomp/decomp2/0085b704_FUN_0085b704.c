// 0085b704 FUN_0085b704 size=298

void FUN_0085b704(undefined *param_1,undefined *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  LPCSTR pCVar3;
  HMODULE hModule;
  FARPROC pFVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar5;
  undefined **ppuVar6;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  byte *local_20;
  int local_1c;
  byte *local_18;
  undefined *local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  local_14 = (undefined *)0x0;
  local_18 = (byte *)0x0;
  local_1c = 0;
  local_20 = (byte *)0x0;
  puStack_34 = &LAB_0085b82e;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_2;
  if (DAT_008c7ed8 == (int *)0x0) {
    DAT_008c7ed8 = (int *)FUN_00803b54((int *)PTR_PTR_00817058,'\x01',0);
    puVar1 = puStack_30;
  }
  puStack_30 = puVar1;
  FUN_00808a2c(param_1,&local_c);
  iVar2 = (**(code **)(*DAT_008c7ed8 + 0x54))(DAT_008c7ed8,local_c);
  if (iVar2 == -1) {
    pCVar3 = FUN_00804df4(param_1);
    hModule = LoadLibraryA(pCVar3);
    if (hModule == (HMODULE)0x0) {
      local_10 = CONCAT31(local_10._1_3_,0xb);
      ppuVar6 = &local_14;
      uVar5 = 0;
      local_14 = param_1;
      FUN_00806798((undefined4 *)PTR_PTR_008c3fa0,(int *)&local_18);
      iVar2 = FUN_0080c3e8((int)PTR_DAT_00807bec,'\x01',local_18,uVar5,ppuVar6);
      FUN_00804350(iVar2);
    }
    FUN_00808a2c(param_1,&local_1c);
    (**(code **)(*DAT_008c7ed8 + 0x3c))(DAT_008c7ed8,local_1c,hModule);
  }
  else {
    hModule = (HMODULE)(**(code **)(*DAT_008c7ed8 + 0x18))(DAT_008c7ed8,iVar2);
  }
  pCVar3 = FUN_00804df4(local_8);
  pFVar4 = GetProcAddress(hModule,pCVar3);
  if (pFVar4 == (FARPROC)0x0) {
    local_10 = CONCAT31(local_10._1_3_,0xb);
    ppuVar6 = &local_14;
    uVar5 = 0;
    local_14 = param_1;
    FUN_00806798((undefined4 *)PTR_PTR_008c3fa0,(int *)&local_20);
    iVar2 = FUN_0080c3e8((int)PTR_DAT_00807bec,'\x01',local_20,uVar5,ppuVar6);
    FUN_00804350(iVar2);
  }
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_0085b835;
  puStack_34 = (undefined1 *)0x85b825;
  FUN_00804958((int *)&local_20,3);
  puStack_34 = (undefined1 *)0x85b82d;
  FUN_00804934(&local_c);
  return;
}

