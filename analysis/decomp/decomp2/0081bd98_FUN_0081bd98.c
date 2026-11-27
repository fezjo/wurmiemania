// 0081bd98 FUN_0081bd98 size=113

void FUN_0081bd98(int *param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined2 extraout_var;
  char cStack_58;
  short sStack_57;
  char acStack_55 [77];
  
  FUN_0080315c((undefined4 *)&cStack_58,0x50,0);
  iVar1 = (**(code **)(*param_1 + 0xc))(param_1,&cStack_58,0x4f);
  if ((cStack_58 == -1) && (sStack_57 == 10)) {
    iVar2 = FUN_008092e8(acStack_55);
    (**(code **)(*param_1 + 0x14))(param_1,(iVar2 + 10) - iVar1,CONCAT22(extraout_var,1));
  }
  else {
    piVar3 = FUN_0080c468((int *)PTR_DAT_00816714,'\x01',(undefined4 *)PTR_PTR_008c3d6c);
    FUN_00804350((int)piVar3);
  }
  return;
}

