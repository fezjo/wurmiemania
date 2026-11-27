// 00825e84 FUN_00825e84 size=48

void FUN_00825e84(int param_1)

{
  HGDIOBJ h;
  
  h = (HGDIOBJ)FUN_0082535c(*(int *)(param_1 + 0x10));
  SelectObject(*(HDC *)(param_1 + 4),h);
  SetROP2(*(HDC *)(param_1 + 4),
          (uint)*(ushort *)(&DAT_008c2780 + (uint)*(byte *)(*(int *)(param_1 + 0x10) + 0x18) * 2));
  return;
}

