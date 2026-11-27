// 00809524 FUN_00809524 size=42

undefined4 * FUN_00809524(char *param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  
  if (param_1 == (char *)0x0) {
    return (undefined4 *)0x0;
  }
  iVar1 = FUN_008092e8(param_1);
  piVar2 = FUN_00809504(iVar1 + 1U);
  puVar3 = FUN_00809314(piVar2,(undefined4 *)param_1,iVar1 + 1U);
  return puVar3;
}

