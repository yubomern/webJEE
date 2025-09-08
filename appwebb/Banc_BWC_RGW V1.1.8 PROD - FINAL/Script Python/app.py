import re
import argparse
import configparser


Substrings =  {
    '  ' : ' ',
    'VERIFY' : 'TX',
    ' ': '_',
    '-': '',
    'EVM_' : '',
    'MASK_' :'' ,
    'SPECTRUM_' : '' ,
    'EHT_MU_' :  '',
    'TEST_' : '',
    'IMPLICIT': 'IMP',
    'BEAMFORMING': 'BMF',
    'CALIBRATION': 'CAL',
    'POWER_' : '',
    'PER':'RX',
    'HE_SU_' : '',
    'TX_TX_' : 'TX_',
    'RX_TX_' : '',
    'VERIFICATION_' : '',
    'DSSS1_' : 'S1_',
    '_ANT' : '_T'
    }

def read_substrings_from_ini(file_path):
    config = configparser.ConfigParser()
    config.read(file_path)
    
    substrings = {}
    for key in config['Substrings']:
        substrings[key.replace('_', ' ')] = config['Substrings'][key]
    return substrings


def extract_sections(filename):
    sections = []
    current_section_lines = []
    section_name = []
    
    with open(filename, 'r') as file:
        for line in file:
            match = re.match(r'^(\d+\..*?)_{3,}', line)
            if match:
                if current_section_lines:
                    sections.append(''.join(current_section_lines))
                    current_section_lines = []
                current_section_lines.append(line)
                section_title = match.group(1).strip()
                section_name.append(section_title)
            else:
                current_section_lines.append(line)
        if current_section_lines:
            sections.append(''.join(current_section_lines))                    
    return sections, section_name


def split_Name(text):
    ant_index = text.find("ANT")
    if (ant_index == -1):
        return text, text
    i = ant_index + 3
    while i < len(text) and text[i].isdigit():
        i += 1
    name = text[:i]
    description = text[i+1:]
    return name, description


def extract_measurements(section_content, Section_Name):
    measurements = []
    lines = section_content.splitlines()
    for line in lines:
        match = re.match(r'^([\w\s]+)\s+:\s+([-+]?\d*\.?\d+)\s+([\w%]+)\s+\((.*?)\)', line)
        if match:
            measurement_name = lines[0]
            measurement_name = measurement_name.split(' _')[0]
            measurement_name = measurement_name.replace('.', '_')
            measurement_name = remove_substrings(measurement_name)
            
            Descreption = match.group(1).strip()
            value = match.group(2).strip()
            unit = match.group(3).strip()
            limits = match.group(4).strip()
            
            lower_limit = None
            higher_limit = None
            
            limit_match = re.match(r'\s*(-?\d+(\.\d+)?)?\s*,?\s*(-?\d+(\.\d+)?)?\s*', limits)
            if limit_match:
                lower_limit_str = limit_match.group(1)
                higher_limit_str = limit_match.group(3)
                
                if lower_limit_str or higher_limit_str:
                    if lower_limit_str:
                        lower_limit = float(lower_limit_str)
                    else:
                        if unit  ==  '%' :
                            lower_limit = 0
                            
                        else :
                            lower_limit = -999
                    
                    if higher_limit_str:
                        higher_limit = float(higher_limit_str)
                    else:
                        if unit  ==  '%' :
                            higher_limit = 100
                        
                        else :
                            higher_limit = 999
                                       
                    if float(higher_limit) ==  float(0) :
                        higher_limit = 100
                                       
                    measurements.append(f"Nom: {measurement_name} Mesurement: {value} Unit: {unit} LowerLimit: {lower_limit}, HigherLimit: {higher_limit}, Descreption: {Descreption}")    
    return measurements


def create_and_fill_text_file(filename, lines):
    with open(filename, 'w+') as file:  
        for line in lines:
            file.write(line + '\n')


def remove_substrings(input_string):
    for  substring, replacesubstring in Substrings.items():
        input_string = input_string.replace(substring, replacesubstring)
    return input_string

def contains_measurement(line):
    # Define the pattern to match the measurements
    pattern = r'\([-+]?\d*\.?\d+,\s*[-+]?\d*\.?\d+\)'
    print(line)
    return re.match(pattern, line) is not None

def filter_sections_with_measurements(sections,section_names ):
    filtered_sections = []
    filtered_names = []
    for section, name in zip(sections,section_names):
        lines = section.splitlines()
        for line in lines:
            if contains_measurement(line):
                filtered_sections.append(section)
                filtered_names.append(name)
                break
    return filtered_sections,filtered_names

def Check_failed(section_name, sections):
    error=''
    index = 0
    for section, name in zip(sections,section_name):
        lines = section.splitlines()
        index = index+1
        for line in lines:
            failed1 = line.find('--- [Failed]  :')
            failed2 = line.find(')  --- [Failed]')
            if failed1 >= 0:
                error = str(line.split(':')[1] + ' : ' + name)
                break
            if failed2 >= 0:
                error = str(line.split(':')[0].strip() + ' : ' + name)
                break
        if error != '':
             break
    return error
    
def Check_Passed(filename):
    with open(filename, 'r') as file:
        for line in file:
            if line.find('*  P A S S  *')!=-1:   
                return 1
        return -1


def extract_first_failed_test(filename):
    # Define the pattern to match the failed test lines
    failed_test_pattern = r'^\d+\.\s.*\s--- \[Failed\]$'
    
    with open(filename, 'r') as file:    
        # Iterate through each line to find the first failed test
        for line in file:
            if line.find('s         --- [Failed]') >=0:
                line = line.split('    ')[0]
                line = line.replace(' ','_')
                return str(line)
    
    return 'None'





"""
with open('Sections.txt', 'w') as file:
         for section in filtered_sections:
                file.write(section + '\n\n\r')
                file.write('===================================================================================================')
                file.write('\n\n\r')
"""


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description='Process log file and extract measurements.')
    parser.add_argument('--input', type=str, required=True, help='Input log file')
    parser.add_argument('--output', type=str, required=True, help='Output results file')
    args = parser.parse_args()

    filename = args.input
    output_filename = args.output

    #filename = 'trace6G.txt'
    #output_filename = 'dist\\results6G.txt'



    passed = int(Check_Passed(filename))   
    sections, section_name = extract_sections(filename)

    if passed == -1 :
        error = Check_failed(section_name,sections)
    mesuremnts = []
    Results = []
    
    for name, section in zip(section_name, sections):
        measurements = extract_measurements(section, name)
        Results.append(measurements)
        
    failed = extract_first_failed_test(filename)
            
    with open(output_filename, 'w') as file:
        for result in Results:
            for mesurment in result:
                file.write(mesurment + '\n')
        file.write('FAILED : ' + str(failed) + '\n')
