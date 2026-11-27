// 00821fe4 FUN_00821fe4 size=139

void FUN_00821fe4(int *param_1,uint *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  bool bVar4;
  undefined1 uStack00000000;
  uint *local_14;
  undefined1 local_10;
  
  bVar4 = &uStack00000000 == (undefined1 *)0x14;
  FUN_00804d40((uint *)param_1[2],param_2);
  if (!bVar4) {
    if (param_2 != (uint *)0x0) {
      uVar2 = FUN_00808b58((char *)param_2);
      if ((char)uVar2 == '\0') {
        local_10 = 0xb;
        local_14 = param_2;
        iVar3 = FUN_0080c4a4((int)PTR_DAT_008168dc,'\x01',(undefined4 *)PTR_PTR_008c3db4,0,&local_14
                            );
        FUN_00804350(iVar3);
      }
    }
    piVar1 = (int *)param_1[1];
    if (piVar1 == (int *)0x0) {
      (**(code **)(*param_1 + 0x20))(param_1,0,param_1[2],param_2);
    }
    else {
      (**(code **)(*piVar1 + 0x20))(piVar1,param_1,param_1[2],param_2);
    }
    FUN_00822164((int)param_1,'\0');
    FUN_00822070((int)param_1,param_2);
    FUN_00822164((int)param_1,'\x01');
  }
  return;
}

