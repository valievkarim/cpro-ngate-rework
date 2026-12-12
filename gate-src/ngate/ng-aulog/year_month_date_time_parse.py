def year_date_time_parse(log_record_date):
    try:
        t_sep = log_record_date.find("T")
        year_month_data = log_record_date[:t_sep]
        # +1 to exclude 'T'
        time_timezome = log_record_date[t_sep + 1:]
    except Exception:
        year_month_data = ''
        time_timezome = ''

    return year_month_data, time_timezome
