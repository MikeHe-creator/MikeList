import sys, json, os, string,random
from openpyxl import load_workbook, Workbook

def format_excel_hyperlink(header_name, value):
    """辅助函数：将特定字段封装为Excel HYPERLINK函数"""
    if header_name == "illustration":
        # 如果图片链接为空，可根据需求决定是否封装，这里默认有值才封装
        return f'=HYPERLINK("{value}", "点击查看图片")' if value else value

    if header_name == "source":
        # 如果 source 为空或 None，链接地址设为 '无'
        link_address = value if value else "无"
        return f'=HYPERLINK("{link_address}", "点击跳转")'
    return value

def generate_id():
    chars = string.ascii_letters + string.digits
    return str(''.join(random.choices(chars, k=8)))

def motified_data(data):
    target_id = data.get("id")
    new_splx = data.get("splx")
    file_path = data.get("excel_file_path")
    if not os.path.exists(file_path):
        newExcel(file_path)
    action = data.get("action")
    wb = load_workbook(file_path)

    # 根据类型选择 Sheet
    sheet_name = "Sheet1" if new_splx == "二次元" else "Sheet2"
    if sheet_name not in wb.sheetnames:
        print(f"Error: Sheet {sheet_name} 不存在")
        return
    ws = wb[sheet_name]

    headers = {ws.cell(row=1, column=col).value: col for col in range(1, ws.max_column + 1)}
    id_col = headers.get("id")

    if action == "delete":
        found = False
        for row in range(2, ws.max_row + 1):
            if str(ws.cell(row=row, column=id_col).value) == str(target_id):
                deleteItem(ws, row)
                found = True
                print(f" 已成功删除 ID 为 {target_id} 的条目")
                break
        if not found:
            print(f"未找到 ID 为 {target_id} 的条目，无法删除")

    elif not target_id:
        data["id"] = generate_id()
        tianjia(ws, headers, data)
    else:
        splx_col = headers.get("splx")
        for row in range(2, ws.max_row + 1):
            if str(ws.cell(row=row, column=id_col).value) == str(target_id):
                current_splx = ws.cell(row=row, column=splx_col).value
                if new_splx == current_splx:
                    yuanbiaoMotify(ws, headers, row, data)
                else:
                    deleteItem(ws, row)
                    tianjia(ws, headers, data)
                break

    wb.save(file_path)
    print(f" 操作完成并已保存至: {file_path}")

def tianjia(ws, headers, data):
    new_row = ws.max_row + 1
    # 遍历表头，确保即使 data 里没传 source，也能触发“无”的封装
    for header_name, col_index in headers.items():
        value = data.get(header_name)

        # 处理超链接封装
        if header_name in ["illustration", "source"]:
            cell_value = format_excel_hyperlink(header_name, value)
        else:
            cell_value = value

        ws.cell(row=new_row, column=col_index).value = cell_value

def yuanbiaoMotify(ws, headers, row, data):
    for key, val in data.items():
        if key in headers:
            # 修改时同样需要检查是否是需要封装的链接字段
            if key in ["illustration", "source"]:
                final_value = format_excel_hyperlink(key, val)
            else:
                final_value = val
            ws.cell(row=row, column=headers[key]).value = final_value

def deleteItem(ws, row):
    ws.delete_rows(row)

def  newExcel(file_path):
    wb = Workbook()
    ws1 = wb.active
    ws1.title = "Sheet1"
    ws2 = wb.create_sheet("Sheet2")
    headers = ["name", "id", "ifWatched", "tag", "RecordYear", "splx", "illustration", "source"]
    for col, header in enumerate(headers, 1):
        ws1.cell(row=1, column=col).value = header
        ws2.cell(row=1, column=col).value = header
    wb.save(file_path)
    print(f"检测到文件不存在，已初始化新表格: {file_path}")

if __name__=="__main__":
    data = json.loads(sys.argv[1])
    print(data)
    motified_data(data)