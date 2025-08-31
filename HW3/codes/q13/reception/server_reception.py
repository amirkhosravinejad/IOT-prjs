from flask import Flask, request, jsonify

app = Flask(__name__)

first_set_total_beds = True

# تخت‌های خالی
beds = []

# API برای ثبت تعداد کل تخت‌ها
@app.route('/hospital/beds', methods=['POST'])
def set_total_beds():
    global beds, first_set_total_beds
    if first_set_total_beds:
        try:
            total_beds = int(request.get_json().get('total_beds'))
            beds = [""] * total_beds
            first_set_total_beds = False
            print(beds)
            return jsonify({'success': True})
        except:
            return jsonify({'success': False})
    else:
        return jsonify({'Message': 'Only one total bed registration is allowed.'})    
        

# API برای پذیرش بیمار جدید
@app.route('/hospital/admit', methods=['POST'])
def admit_patient():
    global beds
    patient_name = request.get_json().get('patient_name')

    for bed_number in range(len(beds)):
        if beds[bed_number] == "":
            beds[bed_number] += patient_name
            print(beds)
            return jsonify({'success': True, 'Bed number': bed_number + 1})
        
    return jsonify({"success": False, 'Message': 'No empty bed available right now!'})    

# API برای دریافت تعداد تخت‌های خالی
@app.route('/hospital/empty-beds', methods=['GET'])
def get_empty_beds():
    global beds
    number_of_empty_beds = 0
    for i in range(len(beds)):
        if (beds[i] == ""):
            number_of_empty_beds += 1
    return jsonify({'empty-beds': number_of_empty_beds})

# API برای خروج بیمار
@app.route('/hospital/discharge', methods=['DELETE'])
def discharge_patient():
    global beds
    patient_name_to_delete = request.get_json().get('patient_name')
    print(patient_name_to_delete)
    try:
        bed_num = beds.index(patient_name_to_delete)
        beds[bed_num] = ""
        print(beds)
        return jsonify({'success': True})
    except ValueError:
        return jsonify({'success': False})

if __name__ == '__main__':
    app.run(debug=True)
