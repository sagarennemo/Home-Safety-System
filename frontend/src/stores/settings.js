import { defineStore } from 'pinia'
import { ref } from 'vue'

export const useSettingsStore = defineStore(
  'settings',
  () => {
    const isArmed = ref(true)

    const sensors = ref([
      { id: 'motion', name: 'Motion detector', enabled: true },
      { id: 'flame', name: 'Flame sensor', enabled: true },
      { id: 'sound', name: 'Sound sensor', enabled: true },
      { id: 'temp_and_hum', name: 'Temperature and Humidity sensor', enabled: true },
    ])

    const maxTemp = ref(40)
    const minTemp = ref(10)
    const maxHum = ref(60)
    const minHum = ref(10)
    const maxNoise = ref(150)

    const INACTIVE_LIMIT = ref(12)

    const activity = ref([])

    const addActivity = (message) => {
      activity.value.unshift({
        message,
        time: new Date().toLocaleTimeString(),
      })

      while (activity.value.length > 5) {
        activity.value.pop()
      }
    }

    const changeState = () => {
      isArmed.value = !isArmed.value
      addActivity(isArmed.value ? 'System was armed' : 'System was disarmed')
    }

    const triggerAlarm = (type) => {
      const messages = {
        motion: 'Motion detected',
        flame: 'Flame detected',
        sound: 'Loud noise detected',
        heat: 'High temperature detected',
        cold: 'Low temperature detected',
        dry: 'Low humidity detected',
        wet: 'High humidity detected',
      }

      addActivity(messages[type] || 'Unknown alert')
    }

    return {
      isArmed,
      sensors,
      maxTemp,
      minTemp,
      maxHum,
      minHum,
      maxNoise,
      INACTIVE_LIMIT,
      activity,
      changeState,
      triggerAlarm,
      addActivity,
    }
  },
  { persist: true },
)
